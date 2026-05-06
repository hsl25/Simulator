#ifndef _LOGIC_GA_H
#define _LOGIC_GA_H

#include <vector>
#include <fstream>

class LGA {
    private:
        std::ifstream inputStream;
        std::vector<std::vector<int>> input_matrix;
        std::vector<int> output_vector;
        std::vector<char> letter_array;
        std::vector<bool> user_input;
        std::vector<char> outputs;
        std::vector<int> expressions_per_output;
        std::vector<int> and_outputs;
        std::vector<int> temp;
        char ch;
        int plus_count = 0; 
        int input_rows = 0;
        int input_cols = 0;
        int num_outputs = 0;

    public:
        void generate_input_matrix();
        void user_inputs();
        void generate_output_matrix();
        void print_outputs();
};

#endif