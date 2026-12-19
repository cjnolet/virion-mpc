#include "virion/ti2_kernels.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
static int32_t signedWord(unsigned word){return word&0x800000?int(word)-0x1000000:int(word);}
int main(int argc,char** argv){
 if(argc!=2)return 2;std::ifstream rows(argv[1]);std::string header;std::getline(rows,header);
 unsigned sr,blocks=0,samples=0,word;
 while(rows>>std::hex>>sr){
  // Entry is immediately before the unconditional BSET #11,SR at $AA1.
  if(sr&0x324400)return 1;
  virion::ti2::Cascade native;native.c[5]=4194304;
  for(unsigned i=0;i<5;++i){if(!(rows>>word))return 2;native.c[i]=signedWord(word);}
  for(auto* history:{&native.hx,&native.hz})for(int i=1;i>=0;--i){if(!(rows>>word))return 2;(*history)[i]=signedWord(word);}
  unsigned count;if(!(rows>>count)||!count||count>512)return 2;
  std::vector<int32_t> expected(count);
  for(auto& value:expected){if(!(rows>>word))return 2;value=native.step(signedWord(word));}
  for(auto value:expected)if(!(rows>>word)||value!=signedWord(word)){std::cerr<<"Single-section live sample mismatch at block "<<blocks<<'\n';return 1;}
  for(auto* history:{&native.hx,&native.hz})for(int i=1;i>=0;--i)
   if(!(rows>>word)||(*history)[i]!=signedWord(word)){std::cerr<<"Live single-section history mismatch\n";return 1;}
  ++blocks;samples+=count;
 }
 if(!rows.eof()||blocks!=128)return 2;
 std::cout<<"PASS: "<<samples<<" live single-section samples and four physical histories\n";
}
