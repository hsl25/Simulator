#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <vector>
#include <cctype>

#include "logic_ga.hpp"


// This function reads from the file and populates the input array 
void LGA::generate_input_matrix() {
    bool checking = 0;
    while (!checking) {
        int choice;
        std::cout << std::endl;
        std::cout << "------------- Enter your file choice: -------------" << std::endl;
        std::cout << std::endl;
        std::cout << "1. Example 1 (type '1)" << std::endl;
        std::cout << "2. Example 2 (type '2')" << std::endl;
        std::cout << "3. Example 3 (type '3')" << std::endl;
        std::cout << "4. Example 4 (type '4')" << std::endl;
        std::cout << "5. Example 5 (type '5')" << std::endl;
        std::cout << std::endl;
        std::cout << "------------------------------------------------------" << std::endl;
        
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear(); // reset error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
            std::cout << "Invalid input - try again." << std::endl;
            continue;
        }

        // Open the file based on user input
        if ((choice >= 1) && (choice <= 5)) {
            if (choice == 1) {
                inputStream.open("lga_example1.txt");
            } else if (choice == 2) {
                inputStream.open("lga_example2.txt");
            } else if (choice == 3) {
                inputStream.open("lga_example3.txt");
            } else if (choice == 4) {
                inputStream.open("lga_example4.txt");
            } else if (choice == 5) {
                inputStream.open("lga_example5.txt");
            }
            checking = !checking;
        } else if ((choice < 1) || (choice > 5)) {
            std::cout << "Number must be between 1 and 5. Try again." << std::endl;
        }
    }

    // Check if the file has been opened successfully
    if(!inputStream) {
        std::cout << "Error: Cannot open File/File corrupted." << std::endl;
    return;
    }

    // Find out the number of letters used in the expressions, and also find the number of expressions
    while (inputStream >> ch) { 
        if (std::isupper(ch)) {
            // Ensure no repeating letters
            bool found = false;
            for (unsigned int i = 0; i < letter_array.size(); i++) {
                if (letter_array[i] == ch) {
                    found = true;
                    break;
                }      
            }
            // If we read a letter, add it to the letter array
            if (!found) {
                letter_array.push_back(ch);
            }
        } else if ((ch == '+') || (ch == '=')) {
            plus_count++;
        }
    }

    std::sort(letter_array.begin(), letter_array.end());

    // For debugging 
    // for (int f = 0; f < letter_array.size(); f++) {
    //   std::cout << letter_array[f] << std::endl;  
    // }
    // std::cout << plus_count << std::endl;

    input_rows = plus_count; // Number of rows = number of plus signs + number of equal signs = number of AND gates 
    input_cols = 2 * letter_array.size(); // For a letter and it's complement

    // This is the input matrix
    input_matrix.resize(input_rows, std::vector<int>(input_cols));

    inputStream.clear(); // Clear EOF and error flags
    inputStream.seekg(0, std::ios::beg);   // Go to beginning of file to read again

    int current_row = 0;
    while(inputStream.get(ch)) {
        // if (std::islower(ch)) {
        //     continue;
        // }
        // if (ch == '=') {
        //     continue;
        // }
        // if (ch == '\'') {
        //     continue;
        // }
        // if (ch == '+') {
        //     continue;
        // }
        if (std::isupper(ch)) {
            int ascii = ch - 'A'; // A = 0, B = 1, C = 2, etc.
            input_matrix[current_row][2*ascii] = 1;
            char next = inputStream.peek();
            if (next == '\'') {
                input_matrix[current_row][2*ascii] = 0;
                input_matrix[current_row][2*ascii + 1] = 1;
                inputStream.get(ch);  // Consume the apostrophe (generated with AI)
            }
        } else if ((ch == '+') || (ch == '\n')) {
            current_row++;
        }
    }

    // For debugging
    // std::cout << "We are on row " << current_row << std::endl;

    // Print the input matrix
    std::cout << "Input matrix from file: " << std::endl;
    for (int i = 0; i < input_rows; i++) {
        for (int j = 0; j < input_cols; j++) {
            std::cout << input_matrix[i][j];
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;

}

void LGA::user_inputs () {
    // Allocate space 
    user_input.resize(letter_array.size());

    for (unsigned int i = 0; i < letter_array.size(); i++) {
        while (true) {
            std::cout << "Enter value for " << letter_array[i] << " (type '0' or '1'):" << std::endl; 
            int temp;
            std::cin >> temp;
            if (temp == 0) {
                user_input[i] = 0;
                break;
            } else if (temp == 1) {
                user_input[i] = 1;
                break;
            } else {
                std::cout << "Invalid input - value must be 0 or 1. Try again." << std::endl;
            }
        }
    }

    std::cout << std::endl;
    std::cout << "Your inputs: " << std::endl;
    for (unsigned int r = 0; r < user_input.size(); r++) {
        std::cout << letter_array[r] << " = " << user_input[r] << std::endl;
    }
}

void LGA::generate_output_matrix() {
    inputStream.clear(); // Clear EOF and error flags
    inputStream.seekg(0, std::ios::beg);   // Go to beginning of file to read again

    // Find out how many outputs we have - x,y,z means 3 outputs
    while (inputStream.get(ch)) {
        if (ch == '\n') {
            num_outputs++;
        }
    }

    inputStream.clear(); // Clear EOF and error flags
    inputStream.seekg(0, std::ios::beg);   // Go to beginning of file to read again

    // Find out how many expressions there are for each output - x = AB + A'C means 2 expressions for output x
    int count = 0;
    int i = 0;
    expressions_per_output.resize(num_outputs);
    while(inputStream.get(ch)) {
        if (ch == '+') {
            count++;
        }
        if (ch == '\n') {
            expressions_per_output[i] = count + 1;
            i++;
            count = 0;
        }
    }

    int current_row = 0;
    temp.resize(0);
    output_vector.resize(0);
    while (current_row < input_rows) {
        for (int j = 0; j < input_cols; j++) {
            if (input_matrix[current_row][j] == 1) {
                if (j % 2 == 0) { // even
                    temp.push_back(user_input[0.5*j]);
                } else { // odd - meaning a prime is used
                    temp.push_back(!(user_input[0.5*(j-1)]));
                }
            }

            if (j == input_cols - 1) {
                bool found = 0;
                while(!found) {
                    for (unsigned int k = 0; k < temp.size(); k++) {
                        if (temp[k] == 0) {
                            found = 1;
                        } 
                    }
                    break;
                }
                output_vector.push_back(!found);
            }
        }
        temp.clear();
        current_row++;
    }

    // For debugging 
    // for (int f = 0; f < expressions_per_output.size(); f++) {
    //     std::cout << expressions_per_output[f] << " expressions" << std::endl;
    // }

    // For debugging 
    // for (int f = 0; f < and_outputs.size(); f++) {
    //     std::cout << "number of rows = " << input_rows << std::endl;
    //     std::cout << "number of cols = " << input_cols << std::endl;
    //     std::cout << "AND outputs:" << std::endl;
    //     std::cout << and_outputs[f] << std::endl;
    // }

    // For debugging
    std::cout << std::endl;
    std::cout << "Output vector:" << std::endl;
    for (unsigned int i = 0; i < output_vector.size(); i++) {
        std::cout << output_vector[i] << " "; 
    }
    std::cout << std::endl;

}

void LGA::print_outputs() {
    outputs.resize(0);

    inputStream.clear(); // Clear EOF and error flags
    inputStream.seekg(0, std::ios::beg);   // Go to beginning of file to read again

    while(inputStream.get(ch)) {
        if (std::islower(ch)) {
            outputs.push_back(ch);
        }
    }

    std::cout << std::endl;
    std::cout << "Output variables: " << std::endl;
    for (unsigned int i = 0; i < outputs.size(); i++) {
        std::cout << outputs[i] << " ";
    }
    std::cout << std::endl;
    std::cout << std::endl;

    int sum = 0;
    int k = 0;
    unsigned int tracker = 0;
    bool done = false;
    for (unsigned int j = 0; j < output_vector.size(); j++) {
        sum += output_vector[j];
        if (!done) {
            tracker += expressions_per_output[k];
            done = !done;
        }
        if (j == (tracker - 1)) {
            if (sum > 0) {
                std::cout << outputs[k] << " = True" << std::endl;
            } else if (sum == 0) {
                std::cout << outputs[k] << " = False" << std::endl;
            }
            sum = 0;
            k++;
            done = !done;
        }
    }

    
}


