#include <iostream>
#include <fstream>
#include <string>
#include <ctype.h>
#include <limits>

#include "simulator.hpp"
#include "circuit.hpp"
#include "fourier.hpp"
#include "logic_ga.hpp"


void Start::circuit_choice() {

    bool check = 0; 
    while(!check) {
        std::cout << std::endl;
        std::cout << "              Enter your circuit choice:              " << std::endl;
        std::cout << std::endl;
        std::cout << "1. Circuit 1 (type '1')" << std::endl;
        std::cout << "2. Circuit 2 (type '2')" << std::endl;
        std::cout << "3. Circuit 3 (type '3')" << std::endl;
        std::cout << "4. Circuit 4 (type '4')" << std::endl;
        std::cout << "5. Circuit 5 (type '5')" << std::endl;

        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear(); // reset error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
            std::cout << "Invalid input - try again." << std::endl;
            continue;
        }

        if ((choice >= 1) && (choice <= 5)) {
            check = !check;
        } else if ((choice < 1) || (choice > 5)) {
            std::cout << "You can only choose a number from 1 to 5. Try again." << std::endl;
        }
        
    }

    std::cout << std::endl;

    example_file = "example" + std::to_string(choice) + ".cir";

    Circuit c1 = Circuit::createCircuitFromFile(example_file.c_str());
    c1.analyseCircuit();	

}

void Start::load_menu () {
    std::cout << std::endl;
    std::cout << "======================================================" << std::endl;
    std::cout << "======================================================" << std::endl;
    std::cout << "========== Welcome to Engineering Simulator ==========" << std::endl;
    std::cout << "======================================================" << std::endl;
    std::cout << "======================================================" << std::endl;
    std::cout << std::endl;
    std::cout << "------------- Enter your simulator choice: -----------" << std::endl;
    std::cout << std::endl;
    std::cout << "1. Circuit Simulator (type '1')" << std::endl;
    std::cout << "2. Graphing Simulator (type '2')" << std::endl;
    std::cout << "3. Logic Gate Array Simulator (type '3')" << std::endl;
    std::cout << std::endl;
    std::cout << "------------------------------------------------------" << std::endl;

    std::cin >> mode;

    while (mode) {
        // std::cout << "Hello" << std::endl;
        if (mode == 1) {
            circuit_choice();
            keep_going();	
            break;
        } else if (mode == 2) {
            Sine mysine;
            mysine.choose_wave();
            keep_going();	
            break;
        } else if (mode == 3) {
            LGA mylga;
            mylga.generate_input_matrix();
            mylga.user_inputs();
            mylga.generate_output_matrix();
            mylga.print_outputs();
            keep_going();
            break;
        }  else if ((mode == 0) || (mode > 3)) {
            std::cin.clear();
            std::cin.ignore(1000,'\n');
            std::cout << "Output invalid - try again." << std::endl;
        }
    }  
}

void Start::load_exit() {
    std::cout << std::endl;
    std::cout << "======================================================" << std::endl;
    std::cout << "======================================================" << std::endl;
    std::cout << "===== Thank you for using Engineering Simulator. =====" << std::endl;
    std::cout << "============= Now lock in. Fun is over. ==============" << std::endl;
    std::cout << "======================================================" << std::endl;
    std::cout << "======================================================" << std::endl;
    }

    bool Start::keep_going () {
    std::cout << "Simulation complete." << std::endl;
    std::cout << "Do you want to go back to the main menu? Type 'yes' or 'no'." << std::endl;
    while (true) {
        std::string response;
        std::cin >> response;

        for (char& c : response) {
            c = tolower(c);
        }

        if (response == "yes"|| response == "y") {
            std::cin.clear();
            std::cin.ignore(1000,'\n');
            load_menu();
            return true;
        } else if ((response == "no") || (response == "n")) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            load_exit();
            return false;
        } else {
            std::cout << "Invalid input. Please type 'yes' or 'no'." << std::endl;
        }

    }
}  

            
	