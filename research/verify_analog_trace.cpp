#include "virion/ti2_analog.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
static int32_t signedWord(unsigned w){return w&0x800000?int(w)-0x1000000:int(w);}
int main(int argc,char** argv){
 if(argc!=2 && argc!=6 && argc!=7)return 2;
 virion::ti2::AnalogCoefficients reference;bool controls=argc>=6;
 if(controls){std::ifstream resource(argv[2]);virion::ti2::FilterTables t;if(!virion::ti2::loadFilterTables(resource,t)||!t.hasAnalog)return 2;
  const auto cut=std::stoi(argv[3]),res=std::stoi(argv[4]),drive=std::stoi(argv[5]);if(cut<0||cut>127||res<0||res>127||drive<0||drive>127)return 2;
  reference=virion::ti2::analogCoefficients(t,virion::ti2::filterCutoff(cut*65536,argc==7?std::stoi(argv[6]):-26908),res*65536,unsigned(drive));}
 std::ifstream rows(argv[1]);std::string header;std::getline(rows,header);
 unsigned sr,blocks=0,samples=0,word;
 while(rows>>std::hex>>sr){
  unsigned poles;if(!(rows>>poles)||poles<1||poles>4||(sr&0x324c00))return 2;
  virion::ti2::AnalogCoefficients c;int32_t* parameters[]{&c.g,&c.retain,&c.input,&c.feedback,&c.coupling,&c.drive};
  for(auto p:parameters){if(!(rows>>word))return 2;*p=signedWord(word);}
  if(controls){const int32_t expected[]{reference.g,reference.retain,reference.input,reference.feedback,reference.coupling,reference.drive};
   for(unsigned i=0;i<6;++i)if(*parameters[i]!=expected[i]){std::cerr<<"Live analog coefficient assignment mismatch\n";return 1;}}
  virion::ti2::AnalogState state;for(auto& p:state.value){if(!(rows>>word))return 2;p=signedWord(word);}
  unsigned frames;if(!(rows>>word))return 2;const auto feedback=signedWord(word);
  if(!(rows>>frames)||!frames||frames>512)return 2;
  std::vector<int32_t> expected(frames);
  for(unsigned i=0;i<frames;++i){if(!(rows>>word))return 2;expected[i]=i?state.step(signedWord(word),c,poles):state.step(signedWord(word),c,poles,feedback);}
  for(unsigned i=0;i<frames;++i){if(!(rows>>word))return 2;if(expected[i]!=signedWord(word)){
   std::cerr<<"Analog sample mismatch block="<<blocks<<" sample="<<i<<" native="<<expected[i]<<" firmware="<<signedWord(word)<<'\n';return 1;}}
  for(unsigned j=0;j<5;++j)if(!(rows>>word)||state.value[j]!=signedWord(word)){
   std::cerr<<"Analog state mismatch block="<<blocks<<" state="<<j<<" native="<<state.value[j]<<" firmware="<<signedWord(word)<<'\n';return 1;}
  ++blocks;samples+=frames;
 }
 if(!rows.eof()||blocks!=128)return 2;
 std::cout<<"PASS: "<<samples<<" live analog ladder samples and all five state words\n";
}
