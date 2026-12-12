#include "dioe/observatory.hpp"
#include <iostream>
int main(int argc,char**) {
    if(argc!=1) return 2;
    dioe::desktop::write_observatory(std::cout,dioe::desktop::collect_observatory());
    return std::cout?0:1;
}
