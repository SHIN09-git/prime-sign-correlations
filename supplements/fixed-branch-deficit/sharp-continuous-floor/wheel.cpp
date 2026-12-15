// Segmented affine sieve for p, 6p-1 and p, 6p+1.
// Usage: ./wheel lo step bins > pairs.bin
// For each cell (lo+i*step,lo+(i+1)*step], two little-endian uint64s:
// count with multiplicity, then sum of offsets from that cell's left end.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <exception>
#include <iostream>
#include <numeric>
#include <string>
#include <stdexcept>
#include <vector>
using u64=std::uint64_t;
using u32=std::uint32_t;
using byte=std::uint8_t;
using i64=std::int64_t;
constexpr u32 W=210;
constexpr u32 BLOCK=1u<<20, MICRO=1u<<15;

struct Divisor {u32 q,inv;};
struct Strike {u32 q,a,b,c;};

u32 inverse(u32 v,u32 p) {
    i64 a=v,b=p,x=1,y=0;
    while(b) {
        i64 k=a/b;
        a-=b*k; std::swap(a,b);
        x-=y*k; std::swap(x,y);
    }
    if(a!=1) throw std::logic_error("nonunit");
    u32 z=(x%p+p)%p;
    if(u64(v)*z%p!=1) throw std::logic_error("inverse");
    return z;
}

std::vector<Divisor> divisors(u64 limit) {
    u32 top=1;
    while(u64(top+1)*(top+1)<=limit) ++top;
    std::vector<byte> composite(top+1);
    std::vector<Divisor> out;
    for(u32 p=2;p<=top;++p) if(!composite[p]) {
        for(u64 k=u64(p)*p;k<=top;k+=p) composite[k]=1;
        if(p>7) out.push_back({p,inverse(6*W,p)});
    }
    return out;
}

template<unsigned MASK>
inline void line(byte* f,u32 len,u32 p,u32& next) {
    u32 j=next;
    for(;j<len;j+=p) f[j]&=MASK;
    next=j-len;
}

template<int SIGNS>
inline void strike(byte* f,u32 len,Strike* s,Strike* end) {
    for(;s!=end;++s) {
        line<0>(f,len,s->q,s->a);
        if constexpr (SIGNS&1) line<2>(f,len,s->q,s->b);
        if constexpr (SIGNS&2) line<1>(f,len,s->q,s->c);
    }
}

template<int SIGNS>
void residue(u64 lo,u64 hi,u32 g,u32 r,const std::vector<Divisor>& primes,
             std::vector<u64>& out) {
    const u64 m0=(lo-r)/W+1, m1=(hi-r)/W+1;
    if(m0>=m1) return;
    std::vector<Strike> rows;
    rows.reserve(primes.size());
    size_t small=0;
    for(auto [q,v]:primes) {
        // q | 6*(W*m+r)+j iff m = -(6r+j)*v mod q, v=(6W)^(-1).
        // j=0 detects q | (W*m+r), since q>7.
        auto root=[&](u32 c)->u32 {
            u32 rem=(u64(c)*v+m0)%q;
            return rem ? q-rem : 0;
        };
        rows.push_back({q,root(6*r),root(6*r-1),root(6*r+1)});
        if(q<=8192) ++small;
    }
    std::vector<byte> flags(BLOCK);
    for(u64 begin=m0;begin<m1;begin+=BLOCK) {
        const u32 n=std::min<u64>(BLOCK,m1-begin);
        Strike *s=rows.data();
        for(u32 j=0;j<n;j+=MICRO) {
            u32 count=std::min(MICRO,n-j);
            std::memset(flags.data()+j,SIGNS,count);
            strike<SIGNS>(flags.data()+j,count,s,s+small);
        }
        strike<SIGNS>(flags.data(),n,s+small,s+rows.size());
        // Trailing padding belongs to the allocated block, not the next interval.
        if(n%8) std::memset(flags.data()+n,0,8-n%8);
        for(u32 i=0;i<n;i+=8) {
            u64 mask;
            std::memcpy(&mask,flags.data()+i,8);
            while(mask) {
                u32 j=i+__builtin_ctzll(mask)/8;
                mask&=mask-1;
                const u64 offset=(begin+j)*W+r-lo;
                const u64 cell=(offset-1)/g;
                ++out[2*cell];
                out[2*cell+1]+=offset-cell*g;
            }
        }
    }
}

int main(int argc,char**argv) try {
    if(argc!=4) throw std::invalid_argument("usage: wheel lo step bins");
    const u64 one=1;
    if(*reinterpret_cast<const byte*>(&one)!=1)
        throw std::runtime_error("little-endian required");
    const u64 lo=std::stoull(argv[1]),g=std::stoull(argv[2]),nb=std::stoull(argv[3]);
    if(lo<(1ull<<27)||lo>=(1ull<<46)||!g||g>(1u<<27)||!nb||nb>(1u<<25)
       || nb>((1ull<<46)-lo)/g) throw std::invalid_argument("out of range");
    const u64 hi=lo+g*nb;
    // In this domain sqrt(6*hi+1)<2^25<lo, so no sieved value is a divisor itself.
    const auto ps=divisors(6*hi+1);
    std::vector<u64> out(2*nb);
    for(u32 r=1;r<W;r++) if(std::gcd(r,W)==1) {
        int mask=(std::gcd(6*r-1,W)==1)+2*(std::gcd(6*r+1,W)==1);
        if(mask==1) residue<1>(lo,hi,g,r,ps,out);
        if(mask==2) residue<2>(lo,hi,g,r,ps,out);
        if(mask==3) residue<3>(lo,hi,g,r,ps,out);
    }
    std::cout.write(reinterpret_cast<const char*>(out.data()),out.size()*sizeof(u64));
    if(!std::cout) throw std::runtime_error("output failed");
    return 0;
} catch(const std::exception& e) {
    std::cerr<<e.what()<<"\n"; return 1;
}
