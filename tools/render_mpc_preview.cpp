#define VIRION_ADAPTER_TEST
#include "../mpc/Virion/src/Virion.cpp"
#include <iostream>
#include <iomanip>
int main() {
    auto plugin=std::make_unique<Virion>();plugin->prepare(48000,128);
    std::array<float,128> l{},r{};float* outputs[]{l.data(),r.data()};
    mpc::ProcessContext ctx;ctx.outputs=outputs;ctx.numOutputs=2;ctx.numFrames=128;ctx.sampleRate=48000;
    for(int program=0;program<plugin->numPrograms();++program) {
        plugin->setProgram(program);plugin->reset();plugin->process(ctx);
        if(!plugin->ready()){std::cerr<<"EDM preset resource failure: "<<plugin->programName(program)<<'\n';return 1;}
    }
    plugin->setProgram(0);plugin->reset();
    for(int n=0;n<4;++n){std::this_thread::sleep_for(std::chrono::milliseconds(30));plugin->process(ctx);}
    std::cout<<"{\"presets_checked\":"<<plugin->numPrograms()<<",\"program\":"<<std::quoted(plugin->programName(0))<<",\"values\":[";
    for(int i=0;i<plugin->numParams();++i){if(i)std::cout<<',';std::cout<<std::setprecision(10)<<plugin->get(i);}
    std::cout<<"]}\n";
}
