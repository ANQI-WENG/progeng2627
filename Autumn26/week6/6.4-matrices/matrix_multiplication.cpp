#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>

std::vector<double> line_to_vector(std::string s){

    std::stringstream ss;
    std::string tmp;
    std::vector<double> out;

    ss << s;
    while(ss >> tmp){ // stod = string to double
        out.push_back(std::stod(tmp));
    }
    return out;
}

std::vector<std::vector<double>> read_matrix_from_file(
    std::string input_file){

    std::ifstream infile;
    infile.open(input_file);
    if(!infile.is_open()){
        std::cout << "Error opening file " << input_file << std::endl;
        std::exit(EXIT_FAILURE);
    }

    std::string line;
    std::vector<std::vector<double>> out;

    while(std::getline(infile, line)){
        out.push_back(line_to_vector(line));
    }

    return out;
}

//scalar product of two vectors
double scalar_product(const std::vector<double>& v1, const std::vector<double>& v2){

    if(v1.size() != v2.size()){
        std::cout << "Error - cannot take scalar product of different-sized vectors" << std::endl;
        return EXIT_FAILURE;
    }

    double sum = 0;

    for(size_t i = 0; i < v1.size(); i++){
        sum = sum + v1[i] * v2[i];
    }
    
    return sum;
}

std::vector<double> matrix_column(const std::vector<std::vector<double>> grid, size_t col){
    std::vector<double> column_vector;

    for(size_t i = 0; i < grid.size(); i++){
        column_vector.push_back(grid[i][col]);
    }

    return column_vector;
}

std::vector<double> matrix_row(const std::vector<std::vector<double>> grid, size_t row){
    return grid[row];
}

std::vector<std::vector<double>> matrix_product(
    const std::vector<std::vector<double>>& m1,
    const std::vector<std::vector<double>>& m2
){
    std::vector<std::vector<double>> product;

    if(m1.empty()||m2.empty()){
        std::cout << "Error = matrix is empty" << std::endl;
        return {};
    }

    if(m1[0].size() != m2.size()){
        std::cout << "Error - #cols in m1 must equal #rows in m2" << std::endl;
        return {};
    }

    for(size_t i = 0; i < m1.size(); i++){
        std::vector<double> row;

        for(size_t j = 0; j < m2[0].size(); j++){

            double cell = scalar_product(matrix_row(m1, i), matrix_column(m2, j));

            row.push_back(cell);
        }

        product.push_back(row);
    }
    return product;
}

void print_matrix(const std::vector<std::vector<double>>& m){
    int rows = m[0].size();
    int cols = m.size();

    for(int i = 0; i < cols; i++){
        for(int j = 0; j < rows; j++){
            std::cout << m[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

int main(int argc, char* argv[]){

    if(argc != 3){
        std::cout << "Two arguments needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<std::vector<double>> m1 = read_matrix_from_file(argv[1]);
    std::vector<std::vector<double>> m2 = read_matrix_from_file(argv[2]);

    std::vector<std::vector<double>> m3 = matrix_product(m1, m2);

    print_matrix(m1);
    std::cout << "*" << std::endl;
    print_matrix(m2);
    std::cout << "=" << std::endl;
    print_matrix(m3);
    
    return EXIT_SUCCESS;
}