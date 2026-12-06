#include <openssl/evp.h>
#include <nlohmann/json.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <array>
#include <iomanip>
#include <sstream>
#include <regex>
#include <limits>
namespace fs=std::filesystem;
using json=nlohmann::json;
static void require(bool b,const char* m){if(!b)throw std::runtime_error(m);}
static std::string digest(const fs::path& p){
 std::ifstream f(p,std::ios::binary);require(bool(f),"cannot open source");
 std::unique_ptr<EVP_MD_CTX,decltype(&EVP_MD_CTX_free)> ctx(EVP_MD_CTX_new(),EVP_MD_CTX_free);
 require(ctx && EVP_DigestInit_ex(ctx.get(),EVP_sha256(),nullptr)==1,"sha256 init failed");
 std::array<char,65536> buf{};
 while(f.read(buf.data(),buf.size())||f.gcount()){
 require(EVP_DigestUpdate(ctx.get(),buf.data(),static_cast<std::size_t>(f.gcount()))==1,"sha256 update failed");}
 require(f.eof()&&!f.bad(),"source read failed");
 std::array<unsigned char,EVP_MAX_MD_SIZE> out{};unsigned int n=0;
 require(EVP_DigestFinal_ex(ctx.get(),out.data(),&n)==1,"sha256 final failed");
 std::ostringstream s;for(unsigned i=0;i<n;++i)s<<std::hex<<std::setw(2)<<std::setfill('0')<<static_cast<unsigned>(out[i]);return s.str();
}
int main(int argc,char** argv){
 try{
 require(argc==5 && std::string(argv[1])=="plan","usage: dioe-image plan SOURCE.iso EXPECTED_SHA256 WORKSPACE");
 require(fs::is_regular_file(argv[2]),"source must be regular file");
 require(std::regex_match(argv[3],std::regex("[0-9a-f]{64}")),"expected lowercase SHA256");
 auto source=fs::canonical(argv[2]);auto workspace=fs::canonical(argv[4]);
 require(fs::is_directory(workspace),"workspace must exist");
 require(fs::is_empty(workspace),"workspace must be empty");
 auto bytes=fs::file_size(source);require(bytes>0 && bytes<=std::numeric_limits<std::uintmax_t>::max()/4,"invalid source size");
 auto actual=digest(source);require(actual==argv[3],"SHA256 mismatch");
 auto available=fs::space(workspace).available;
 bool enough=available>=bytes*4;
 std::cout<<json({{"mode","read-only"},{"source",source.string()},{"sha256",actual},{"source_bytes",bytes},{"workspace",workspace.string()},{"available_bytes",available},{"estimated_minimum_bytes",bytes*4},{"space_gate",enough},{"phases",{"extract","stage-overlay","repack","verify-boot"}},{"build_authorized",false}}).dump(2)<<'\n';
 return enough?0:3;
 }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 2;}
}
