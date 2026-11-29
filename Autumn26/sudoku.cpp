#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

int twod_to_oned(int row, int col, int rowlen){
    return row*rowlen + col;
}

int mfind(int n, const std::vector<int>& v){
    for(int i = 0; i < v.size(); i++){
        
        if(n == v[i]){
            return i;
        }
    }
    return -1;
}

// testing the mfind function
//int main(){
//    std::vector<int> v = {0, 3, 6, 2};
//    int n = 6;
//
//    std::cout << mfind(n, v) << std::endl;
//}

bool check_sequence(const std::vector<int>& v){
    for(int i = 0; i < v.size(); i++){
        if((v[i] > v.size())||(v[i] < 1)){
            return false;
        }
    }
    return true;
}

// testing check_sequence function
//int main(){
//    std::vector<int> v1 = {3, 1, 2};
//    std::vector<int> v2 = {1, 1, -12, 1, 5};
//    std::vector<int> v3 = {3, 2, 5};

//    std::cout << check_sequence(v1) << std::endl;
//    std::cout << check_sequence(v2) << std::endl;
//    std::cout << check_sequence(v3) << std::endl;
//}

void get_row(int r, const std::vector<int>& in, std::vector<int>& out){
    int rowlen = std::sqrt(in.size());
    out.clear();
    for(int i = 0; i < rowlen; i++){
        out.push_back(in[twod_to_oned(r, i, rowlen)]);
    }
}

// testing get_row function
//int main(){
//    std::vector<int> vin1 {1, 2, 3, 4, 4, 1, 2, 76, 4, 4, 4, 1, 9, 4, 1, -7};
//    std::vector<int> vout;
//
//    get_row(0, vin1, vout);
//
//    for(int i = 0; i < vout.size(); i++){
//        std::cout << vout[i] << " ";
//    }
//}

void get_col(int c, const std::vector<int>& in, std::vector<int>& out){
    int rowlen = std::sqrt(in.size());
    out.clear();
    for(int i = 0; i < rowlen; i++){
        out.push_back(in[twod_to_oned(i, c, rowlen)]);
    }
}

//int main(){
//    std::vector<int> vin1 {1, 2, 3, 4, 4, 1, 2, 76, 4, 4, 4, 1, 9, 4, 1, -7};
//    std::vector<int> vout;

//    get_col(0, vin1, vout);

//    for(int i = 0; i < vout.size(); i++){
//        std::cout << vout[i] << " ";
//    }
//}

void get_subsq(int subs, const std::vector<int>& in, std::vector<int>& out){
    int rowlen = std::sqrt(in.size());
    int b = std::sqrt(rowlen);
    int start_row = (subs/b)*b;
    int start_col = (subs%b)*b;

    out.clear();
    for(int i = 0; i < b; i++){
        for(int j = 0; j < b; j++){
            out.push_back(in[twod_to_oned(start_row + 1, start_col + j, rowlen)]);
        }
    }
}

// testing get_subsq function

bool valid_sudoku(const std::vector<int>& g){
    int side = std::sqrt(g.size());
    std::vector<int> seq;

    // for each row
    for(int i = 0; i < side; i++){
        seq.clear();
        get_row(i, g, seq);

        if(!check_sequence(seq)){
            return false;
        }
    }

    // for each column
    for(int i = 0; i < side; i++){
        seq.clear();
        get_col(i, g, seq);

        if(!check_sequence(seq)){
            return false;
        }
    }

    // for each subsquare
    for(int i = 0; i < side; i++){
        seq.clear();
        get_subsq(i, g, seq);

        if(!check_sequence(seq)){
            return false;
        }
    }

    return true;
}

int main(int argc, char* argv[]){

    if(argc != 2){
        std::cout << "One argument needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<int> s;

    // reading sudoku from the text file
    std::ifstream infile;
    infile.open(argv[1]);

    if(!infile.is_open()){
        std::cout << "Error, can't open input file" << std::endl;
        return EXIT_FAILURE;
    }

    int tmp;

    while(infile >> tmp){
        s.push_back(tmp);
    }
    // finish reading sudoku from text file

    int side = std::sqrt(s.size());

    for(int i = 0; i < side; i++){
        for(int j = 0; j < side; j++){
            std::cout << s[twod_to_oned(i, j, side)] << " ";
        }
        std::cout << std::endl;
    }

    bool valid = valid_sudoku(s);

    if(valid){
        std::cout << "Valid" << std::endl;
    }

    else{
        std::cout << "Not valid" << std::endl;
    }
}