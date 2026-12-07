#include "dioe/store.hpp"
#include <fcntl.h>
#include <unistd.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <cerrno>
#include <cstdint>
#include <stdexcept>
#include <string_view>
namespace dioe {
namespace {
constexpr unsigned limit=65536;
void encode(std::string& s, uint32_t n) {
    for(int i=0;i<4;++i) s.push_back(static_cast<char>(n>>(8*i)));
}
uint32_t decode(const char* p) {
    uint32_t n=0;
    for(int i=0;i<4;++i) n |= uint32_t(static_cast<unsigned char>(p[i]))<<(8*i);
    return n;
}
uint32_t crc(std::string_view s) {
    uint32_t c=0xffffffff;
    for(unsigned char b:s) {
        c^=b;
        for(int i=0;i<8;++i) c=(c>>1)^((c&1)?0xedb88320u:0u);
    }
    return ~c;
}
size_t read_exact(int fd,char* p,size_t n) {
    size_t done=0;
    while(done<n) {
        auto r=::read(fd,p+done,n-done);
        if(r<0 && errno==EINTR) continue;
        if(r<0) throw std::runtime_error("WAL read");
        if(!r) break;
        done+=static_cast<size_t>(r);
    }
    return done;
}
void write_all(int fd,std::string_view s) {
    while(!s.empty()) {
        auto n=::write(fd,s.data(),s.size());
        if(n<0 && errno==EINTR) continue;
        if(n<=0) throw std::runtime_error("WAL write");
        s.remove_prefix(static_cast<size_t>(n));
    }
}
}
Store::Store(const std::filesystem::path& path) {
    fd_=::open(path.c_str(),O_RDWR|O_CREAT|O_APPEND|O_CLOEXEC|O_NOFOLLOW|O_NONBLOCK,0600);
    if(fd_<0) throw std::runtime_error("WAL open");
    try {
        struct stat st{};
        if(::fstat(fd_,&st) || !S_ISREG(st.st_mode) || ::flock(fd_,LOCK_EX|LOCK_NB))
            throw std::runtime_error("WAL type or lock");
        if(::lseek(fd_,0,SEEK_SET)<0) throw std::runtime_error("WAL seek");
        for(;;) {
            char h[12];
            auto n=read_exact(fd_,h,sizeof h);
            if(!n) break;
            if(n!=sizeof h) throw std::runtime_error("incomplete WAL header; preserve for recovery");
            auto k=decode(h),v=decode(h+4);
            if(!k || k>limit || v>limit) throw std::runtime_error("WAL length");
            std::string payload(k+v,'\0');
            if(read_exact(fd_,payload.data(),payload.size())!=payload.size())
                throw std::runtime_error("incomplete WAL payload; preserve for recovery");
            std::string checked(h,8); checked+=payload;
            if(crc(checked)!=decode(h+8)) throw std::runtime_error("WAL checksum");
            data_[payload.substr(0,k)]=payload.substr(k);
        }
    } catch(...) { ::close(fd_); fd_=-1; throw; }
}
Store::~Store() { if(fd_>=0) ::close(fd_); }
void Store::put(const std::string& key,const std::string& value) {
    if(poisoned_) throw std::runtime_error("WAL requires reopen");
    if(key.empty() || key.size()>limit || value.size()>limit) throw std::invalid_argument("record length");
    std::string header; encode(header,key.size()); encode(header,value.size());
    std::string payload=key+value;
    auto checksum=crc(header+payload);
    encode(header,checksum);
    try {
        write_all(fd_,header+payload);
        if(::fsync(fd_)) throw std::runtime_error("WAL fsync");
        data_[key]=value;
    } catch(...) { poisoned_=true; throw; }
}
std::optional<std::string> Store::get(const std::string& key) const {
    if(poisoned_) throw std::runtime_error("WAL requires reopen");
    auto it=data_.find(key);
    if(it==data_.end()) return std::nullopt;
    return it->second;
}
}
