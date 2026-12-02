#include <iostream>
#include <fstream>
#include <string>

int main(int argc, char* argv[]){
    std::ifstream infile(argv[1]);
    if(!infile.is_open()){
        std::cout << "Error opening file" << std::endl;
        return 1;
    }

    std::string line;
    while(std::getline(infile, line)){
        std::cout << line << std::endl;
    }

    infile.close();
}