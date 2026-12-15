// Independent check for bands of odd integers. No wheel and no modular inverses.
// ./odd lo step bins : same binary output as wheel.cpp, for even lo and
// power-of-two 2 <= step <= 2^21.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <string>
using U=std::uint64_t;
using I=std::uint32_t;
using B=std::uint8_t;
constexpr I BIG=1u<<20, SMALL=1u<<15;

struct State { I p,base,minus,plus; };
std::vector<I> linear_primes(U cap) {
    I top=1;
    while(U(top)*top<=cap) ++top;
    std::vector<I> primes;
    std::vector<bool> seen(top+1);
    for(I k=2;k<top;++k) {
        if(!seen[k]) primes.push_back(k);
        for(I q:primes) {
            if(U(k)*q>=top) break;
            seen[k*q]=true;
            if(k%q==0) break;
        }
    }
    return primes;
}
template<int BIT>
inline void mark(I& i, I step, B *data, I len) {
    I j=i;
    while(j<len) {data[j]|=BIT; j+=step;}
    i=j-len;
}
void apply(std::vector<State>& v, B *data,I len) {
    for(State& r:v) {
        mark<4>(r.base,r.p,data,len);
        mark<1>(r.minus,r.p,data,len);
        mark<2>(r.plus,r.p,data,len);
    }
}
int main(int argc,char**argv) try {
    if(argc!=4) throw std::invalid_argument("usage: odd lo step bins");
    U lo=std::stoull(argv[1]),g=std::stoull(argv[2]),m=std::stoull(argv[3]);
    if(lo%2 || lo<(1ull<<27) || lo>=(1ull<<46) || g<2 || (g&(g-1))
       ||g>2*BIG || m==0 || m>((1ull<<46)-lo)/g)
        throw std::invalid_argument("bounds");
    U one=1;
    if(*reinterpret_cast<const B*>(&one)!=1)
        throw std::runtime_error("little-endian required");
    const U hi=lo+m*g;
    std::vector<State> small,large;
    for(I p:linear_primes(6*hi+1)) if(p>=5) {
        // n=2v+1. A prime p>=5 satisfies p^2=1 mod 12.
        // To solve 12v+b=0 mod p choose 12v+b=p*((b*p) mod 12).
        I shift=(lo/2)%p;
        auto at=[&](I r){return r>=shift?r-shift:r+p-shift;};
        auto partner=[&](I b){return at((p*((p*b)%12)-b)/12);};
        (p<5000?small:large).push_back({p,at((p-1)/2),partner(5),partner(7)});
    }
    std::vector<B> marks(BIG);
    constexpr U count[]={2,1,1,0,0,0,0,0};
    I multiple_three=(4-lo/2%3)%3;
    for(U cursor=0;cursor<(hi-lo)/2;cursor+=BIG) {
        I len=std::min<U>(BIG,(hi-lo)/2-cursor);
        std::fill_n(marks.begin(),len,B(0));
        mark<4>(multiple_three,3,marks.data(),len);
        for(I s=0;s<len;s+=SMALL)
            apply(small,marks.data()+s,std::min(SMALL,len-s));
        apply(large,marks.data(),len);
        if(len%(g/2)) throw std::logic_error("cell alignment");
        for(I s=0;s<len;s+=g/2) {
            U totals[2]={0,0};
            for(I j=0;j<g/2;++j) {
                U v=count[marks[s+j]];
                totals[0]+=v;
                totals[1]+=(2*j+1)*v;
            }
            std::cout.write(reinterpret_cast<const char*>(totals),sizeof totals);
        }
    }
    if(!std::cout) throw std::runtime_error("output");
    return 0;
} catch(const std::exception& e){
    std::cerr<<e.what()<<"\n";return 1;
}
