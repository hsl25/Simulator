#ifndef _SIMULATOR_H
#define _SIMULATOR_H

#include <string>

class Start {
    private:
        int mode;
        int choice;
        std::string example;
        std::string example_file;

    public:
        void circuit_choice();
        void load_menu();
        void load_exit();
        bool keep_going();
};

#endif