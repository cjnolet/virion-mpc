#pragma once
#include <filesystem>
#include <cctype>

struct VirionPresetEntry {
    std::string name;
    virion::Patch patch;
    std::array<unsigned,2> categories{};
    bool user=false;
};
struct VirionPresetLibrary {
    std::vector<VirionPresetEntry> entries;
    std::array<std::vector<int>,25> categories;
    size_t rejectedFiles=0,userCount=0;
    std::string userDirectory;
    void load() {
        for(int bank=1;bank<=2;++bank) {
            const auto path=mpc::contentPath("Presets/EDM-Soundbank-"+std::to_string(bank)+".mid");
            if(!loadFile(path,false,bank))throw std::runtime_error("Missing or invalid EDM bank: "+path);
        }
        namespace fs=std::filesystem;
        const fs::path folder(mpc::pluginFolder());
        if(folder.parent_path().filename()=="VST2 Plugins") {
            const auto directory=folder.parent_path().parent_path()/"Virion";
            userDirectory=directory.string();std::error_code error;
            fs::create_directory(directory,error);error.clear();
            std::vector<fs::path> files;
            for(fs::directory_iterator it(directory,fs::directory_options::skip_permission_denied,error),end;!error && it!=end;it.increment(error)) {
                if(it->is_symlink(error) || !it->is_regular_file(error)){error.clear();continue;}
                auto ext=it->path().extension().string();for(auto& ch:ext)ch=char(std::tolower(static_cast<unsigned char>(ch)));
                if(ext==".syx" || ext==".sysex" || ext==".mid" || ext==".midi")files.push_back(it->path());
            }
            std::sort(files.begin(),files.end());
            for(const auto& file:files) {
                const auto size=fs::file_size(file,error);
                if(error || size>8*1024*1024 || !loadFile(file.string(),true,0))++rejectedFiles;
                error.clear();
            }
        }
    }
    bool loadFile(const std::string& path,bool user,int bank) {
        std::ifstream input(path,std::ios::binary);virion::VirusBank data;
        if(!input || !virion::loadVirusBank(input,data) || data.patches.empty() || (!user && data.patches.size()!=128))return false;
        for(size_t i=0;i<data.patches.size();++i) {
            if(entries.size()>=8192)return false;
            const auto& source=data.patches[i];const auto converted=virion::importVirusSingle(source);
            char prefix[16];std::snprintf(prefix,sizeof(prefix),"%d:%03u ",bank,unsigned(i+1));
            const auto name=user?"USER "+std::filesystem::path(path).stem().string().substr(0,12)+": "+source.name():std::string(prefix)+source.name();
            const int index=int(entries.size());
            entries.push_back({name,converted.patch,{{source.parameters[251],source.parameters[252]}},user});
            categories[0].push_back(index);
            if(user){categories[1].push_back(index);++userCount;}
            unsigned a=source.parameters[251],b=source.parameters[252];bool classified=false;
            if(a>0 && a<23){categories[a+2].push_back(index);classified=true;}
            if(b>0 && b<23 && b!=a){categories[b+2].push_back(index);classified=true;}
            if(!classified)categories[2].push_back(index);
        }
        return true;
    }
};
