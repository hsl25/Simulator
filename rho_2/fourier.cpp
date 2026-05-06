#include <iostream>
#include <cmath>
#include <string>
#include <vector>
#include <limits>

#include "fourier.hpp"


// This plots the sine curve 
// Invalid input checking is still needed 
bool Sine::sine_plotter() {
    // Input user values 
    bool check = 0;

    while (!check) {
        std::cout << "Enter a frequency between 0 and 100." << std::endl;
        std::cin >> frequency;

        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }

        if ((frequency >= 0) && (frequency <= 100)) {
            check = !check;
        } else if ((frequency < 0) || (frequency > 100)) {
            std::cout << "Frequency must be between 0 and 100. Try again" << std::endl;
        }
    }

    check = 0;
    while (!check) {
        std::cout << "Enter the point on the screen where you want the curve to be centred as a value beteween 80 and 150." << std::endl;
        std::cin >> centre;
        
        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }
        
        if ((centre >= 80) && (centre <= 150)) {
            check = !check;
        } else if ((centre < 80) || (centre > 150)) {
            std::cout << "Centre must be between 80 and 150. Try again" << std::endl;
        } 
    }

    check = 0;
    while (!check) {
        std::cout << "Enter an amplitude - it must be lower than 100." << std::endl;
        std::cin >> amplitude;

        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }

        if (amplitude < 100) {
            check = !check;
        } else if (amplitude >= 100) {
            std::cout << "Amplitude must be less than centre point. Try again." << std::endl;
        } 
    }

    check = 0;
    while (!check) {
        std::cout << "Enter an phase in degrees." << std::endl;
        std::cin >> phase;

        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }

        if ((phase >= 0) || (phase <= 0)) {
            check = !check;
        } 
    }
    
    double y = 0;
    double x = 0;
    int t = 0;
    phase_radians = phase * (PI/180);

    while (1) {
        y = centre + (amplitude * sin((2*PI*frequency*x) + phase_radians));
        std::cout << "[x] = " << x << "    [y] = " << y << ":" << "\033[" << int(y) << "G" << "\033[31m*\033[0m";
        std::cout << "\033[" << int(centre) << "G" << "|" << std::endl;
        x += sine_increment;
        t++;
        if (t == 1000) {
            return false;
        }
    }

    return true;
}

    // This plots the sine curve 
// Invalid input checking is still needed 
bool Sine::cosine_plotter() {
    // Input user values 
    bool check = 0;

    while (!check) {
        std::cout << "Enter a frequency between 0 and 100." << std::endl;
        std::cin >> frequency;

        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }

        if ((frequency >= 0) && (frequency <= 100)) {
            check = !check;
        } else if ((frequency < 0) || (frequency > 100)) {
            std::cout << "Frequency must be between 0 and 100. Try again" << std::endl;
        }
    }

    check = 0;
    while (!check) {
        std::cout << "Enter the point on the screen where you want the curve to be centred as a value beteween 80 and 150." << std::endl;
        std::cin >> centre;
        
        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }
        
        if ((centre >= 80) && (centre <= 150)) {
            check = !check;
        } else if ((centre < 80) || (centre > 150)) {
            std::cout << "Centre must be between 80 and 150. Try again" << std::endl;
        } 
    }

    check = 0;
    while (!check) {
        std::cout << "Enter an amplitude - it must be lower than 100." << std::endl;
        std::cin >> amplitude;

        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }

        if (amplitude < 100) {
            check = !check;
        } else if (amplitude >= 100) {
            std::cout << "Amplitude must be less than centre point. Try again." << std::endl;
        } 
    }

    check = 0;
    while (!check) {
        std::cout << "Enter an phase in degrees." << std::endl;
        std::cin >> phase;

        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }

        if ((phase >= 0) || (phase <= 0)) {
            check = !check;
        } 
    }

    double y = 0;
    double x = 0;
    int t = 0;
    phase_radians = phase * (PI/180);

    while (1) {
        y = centre + (amplitude * cos((2*PI*frequency*x) + phase_radians));
        std::cout << "[x] = " << x << "    [y] = " << y << ":" << "\033[" << int(y) << "G" << "\033[32m*\033[0m";
        std::cout << "\033[" << int(centre) << "G" << "|" << std::endl;
        x += cosine_increment;
        t++;
        if (t == 1000) {
            return false;
        }
        
    }

    return true;
}

bool Sine::square_plotter() {
    bool check = 0;
    while(!check) {
        std::cout << "Enter the number of square wave coefficients." << std::endl;
        std::cin >> swc;

        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }

        if (swc < 0) {
            std::cout << "Number of coefficients cannot be negative." << std::endl;
        } else if (swc > 0) {
            check = !check;
        } 
    }

    check = 0;
    while (!check) {
        std::cout << "Enter the point on the screen where you want the curve to be centred as a value beteween 80 and 150." << std::endl;
        std::cin >> centre;
        
        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }
        
        if ((centre >= 80) && (centre <= 150)) {
            check = !check;
        } else if ((centre < 80) || (centre > 150)) {
            std::cout << "Centre must be between 80 and 150. Try again" << std::endl;
        } 
    }
    
    check = 0;
    while(!check) {
        std::cout << "Enter an amplitude between 0 and 100." << std::endl;
        std::cin >> amplitude_sw;

        if (std::cin.fail()) {
            std::cin.clear(); // reset error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
            std::cout << "Invalid input - try again." << std::endl;
            continue;
        }

        if ((amplitude_sw >= 0) && (amplitude_sw <= 100)) {
            check = !check;
        } else if ((amplitude_sw < 0) || (amplitude_sw > 100)) {
            std::cout << "Amplitude must be between 0 and 100 - try again." << std::endl;
        } 
    }

    square_elements.resize(swc);

    for (int i = 0; i < swc; i++) {
        int n = (2 * i) + 1; // This gives us odd coefficients only - 1, 3, 5, 7, 9, etc.
        square_elements[i] = 4.0/(n*PI);

    }

    int t = 0;

    while (1) {
        double square_result = 0;
        for (int l = 0; l < swc; l++) {
            int n = (2 * l) + 1; // This gives us odd coefficients only - 1, 3, 5, 7, 9, etc.
            square_result += amplitude_sw*(square_elements[l] * sin(2* n * PI * x));
        }
        std::cout << "[x] = " << x << "    [y] = " << square_result << ":" << "\033[" << int(square_result + centre) << "G" << "\033[33m*\033[0m";
        std::cout << "\033[" << int(centre) << "G" << "|" << std::endl;
        x += square_increment;
        t++;
        if (t == 1000) {
            return false;
        }
    }

    return true;

}

bool Sine::sawtooth_plotter() {
    bool check = 0;
    while (!check) {
        std::cout << "Enter the number of sawtooth wave coefficients." << std::endl;
        std::cin >> saw_wc;

        if (std::cin.fail()) {
            std::cin.clear(); // reset error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
            std::cout << "Invalid input - try again." << std::endl;
            continue;
        }

        if (saw_wc >=0) {
            check = !check;
        } else if (saw_wc < 0) {
            std::cout << "Number of coefficients must be positive." << std::endl;
        } 

    }
    
    check = 0;
    while(!check) {
        std::cout << "Enter an amplitude between 0 and 100." << std::endl;
        std::cin >> amplitude_sw;

        if (std::cin.fail()) {
            std::cin.clear(); // reset error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
            std::cout << "Invalid input - try again." << std::endl;
            continue;
        }

        if ((amplitude_sw >= 0) && (amplitude_sw <= 100)) {
            check = !check;
        } else if ((amplitude_sw < 0) || (amplitude_sw > 100)) {
            std::cout << "Amplitude must be between 0 and 100 - try again." << std::endl;
        } 
    }

    check = 0;
    while (!check) {
        std::cout << "Enter the point on the screen where you want the curve to be centred as a value beteween 80 and 150." << std::endl;
        std::cin >> centre;
        
        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }
        
        if ((centre >= 80) && (centre <= 150)) {
            check = !check;
        } else if ((centre < 80) || (centre > 150)) {
            std::cout << "Centre must be between 80 and 150. Try again" << std::endl;
        } 
    }

    saw_elements.resize(saw_wc);

    for (int i = 0; i < saw_wc; i++) {
        if ((i+1) % 2 != 0) { // Odd harmonics 
            saw_elements[i] = 2.0 / ((i+1) * PI);
        } else { // Even harmonics
            saw_elements[i] = -1.0 / ((i+1) * PI);
        }
    }

    int t = 0;

    while(1) {
        double saw_result = 0;
        for (int l = 0; l < saw_wc; l++) {
            saw_result += amplitude_sw*(saw_elements[l] * sin(2 * (l+1) * PI * x));
        }
        // This line centres the cursor at the point where the value of the wave should be plotted - as opposed to looping towards that point. 
        std::cout << "[x] = " << x << "    [y] = " << saw_result << ":" << "\033[" << int(50 + saw_result + centre) << "G" << "\033[95m*\033[0m";
        // This line prints a vertical bar at the centre point to show the equilibrium point. 
        std::cout << "\033[" << int(centre) << "G" << "|" << std::endl;
        x += saw_increment;
        t++;
        if (t == 1000) {
            return false;
        }
    }

    return true;
}

bool Sine::fourier_plotter() {

    bool check = 0;
    while (!check) {
        std::cout << "Enter the number of Fourier Series coefficients." << std::endl;
        std::cin >> fourier_wc;

        if (std::cin.fail()) {
            std::cin.clear(); // reset error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
            std::cout << "Invalid input - try again." << std::endl;
            continue;
        }

        if (fourier_wc >=0) {
            check = !check;
        } else if (fourier_wc < 0) {
            std::cout << "Number of coefficients must be positive." << std::endl;
        } 

    }

    fourier_cos_elements.resize(fourier_wc);
    fourier_sin_elements.resize(fourier_wc);

    check = 0;
    while(!check) {
        std::cout << "Enter an amplitude between 0 and 10." << std::endl;
        std::cin >> fourier_amplitude;

        if (std::cin.fail()) {
            std::cin.clear(); // reset error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
            std::cout << "Invalid input - try again." << std::endl;
            continue;
        }

        if ((fourier_amplitude >= 0) && (fourier_amplitude <= 10)) {
            check = !check;
        } else if ((fourier_amplitude < 0) || (fourier_amplitude > 10)) {
            std::cout << "Amplitude must be between 0 and 20 - try again." << std::endl;
        } 
    }

    check = 0;
    while (!check) {
        std::cout << "Enter the point on the screen where you want the curve to be centred as a value beteween 100 and 150." << std::endl;
        std::cin >> centre;
        
        if (std::cin.fail()) {
        std::cin.clear(); // reset error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
        std::cout << "Invalid input - try again." << std::endl;
        continue;
        }
        
        if ((centre >= 100) && (centre <= 150)) {
            check = !check;
        } else if ((centre < 100) || (centre > 150)) {
            std::cout << "Centre must be between 100 and 150. Try again" << std::endl;
        } 
    }

    check = 0;
    while (!check) {
        std::cout << "Enter a frequency between 0 and 0.1." << std::endl;
        std::cin >> fourier_frequency;

        if (std::cin.fail()) {
            std::cin.clear(); // reset error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
            std::cout << "Invalid input - try again." << std::endl;
            continue;
        }

        if ((fourier_frequency >= 0) && (fourier_frequency <= 0.1)) {
            check = !check;
        } else if ((fourier_frequency < 0) || (fourier_frequency > 0.1)) {
            std::cout << "Frequency must be between 0 and 0.1. Try again" << std::endl;
        } 
    }


    // Obtain the Fourier Coefficients from the user
    check = 0;
    for (int h = 1; h <= fourier_wc; h++) {
        while (!check) {
            std::cout << "Enter cos coefficient #" << h << ":" << std::endl;
            std::cin >> fourier_cos_elements[h-1];

            if (std::cin.fail()) {
                std::cin.clear(); // reset error flag
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
                std::cout << "Invalid input - try again." << std::endl;
                continue;
            }

            if ((h >= 0) || (h < 0)) {
                check = !check;
            } 
        } 
        check = 0;
    }

    check = 0;
    for (int g = 1; g <= fourier_wc; g++) {
        bool check = 0;
        while (!check) {
            std::cout << "Enter sine coefficient #" << g << ":" << std::endl;
            std::cin >> fourier_sin_elements[g-1];

            if (std::cin.fail()) {
                std::cin.clear(); // reset error flag
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
                std::cout << "Invalid input - try again." << std::endl;
                continue;
            }

            if ((g >= 0) || (g < 0)) {
                check = !check;
            } 
        }
        check = 0;
    }

    int t = 0;
    x = 0;
    double max_value = 0;
    double min_value = 0;

    for (int q = 0; q < 1500; q++) {
        double wave_value = 0;
        for (int d = 0; d < fourier_wc; d++) {
            cos_value = fourier_cos_elements[d] * cos((d+1) * 2 * PI * fourier_frequency * x);
            sine_value = fourier_sin_elements[d] * sin((d+1) * 2 * PI * fourier_frequency * x);
            wave_value += cos_value + sine_value;
        }
        wave_value = wave_value * fourier_amplitude;

        if (q == 0) {
            min_value = wave_value;
            max_value = wave_value;
        } else {
            if (wave_value < min_value) {
                min_value = wave_value;
            }

            if (wave_value > max_value) {
                max_value = wave_value;
            }

            x += fourier_increment;
        
        }
    }

    x = 0; // Reset for plotting 

    while (1) {
        double wave_value = 0;
        for (int d = 0; d < fourier_wc; d++) {
            cos_value = fourier_cos_elements[d] * cos((d+1) * 2 * PI * fourier_frequency * x);
            sine_value = fourier_sin_elements[d] * sin((d+1) * 2 * PI * fourier_frequency * x);
            wave_value += cos_value + sine_value;
        }
        wave_value = fourier_amplitude * wave_value;

        std::cout << "[x] = " << x << "    [y] = " << wave_value << ":" << "\033[" << int(wave_value + centre) << "G" << "\033[1;36m*\033[0m";
        std::cout << "\033[" << int(centre) << "G" << "|" << std::endl;
        x += fourier_increment;
        t++;
        if (t == 1500) {
            return false;
        }
    }

    return true;

}

bool Sine::choose_wave() {
    while (true) {
        std::cout << std::endl;
        std::cout << "------------- Enter your wave choice:--------------" << std::endl;
        std::cout << std::endl;
        std::cout << "1. Sine wave (type '1)" << std::endl;
        std::cout << "2. Cosine wave (type '2')" << std::endl;
        std::cout << "3. Square wave (type '3')" << std::endl;
        std::cout << "4. Sawtooth wave (type '4')" << std::endl;
        std::cout << "5. Choose your own Fourier Series Coefficients (type '5')" << std::endl;
        std::cout << std::endl;
        std::cout << "---------------------------------------------------" << std::endl;
        
        std::cin >> wave_type;

        // Generated with Chat GPT to raise errors when letter or other characters are input by the user. 
        // The first line checks if cin fails to extract user input - the failbit flag gets set inside...
        // ...std::cin and the stream stops working so if this occurs, there has been an invalid input.
        // 'std::numeric_limits<std::streamsize>::max()' provides a very large number so that we can...
        // ...make sure that the entire invalid line is erased 
        if (std::cin.fail()) {
            std::cin.clear(); // reset error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
            std::cout << "Invalid input - try again." << std::endl;
            continue;
        }

        if ((wave_type >= 1) && (wave_type <= 5)) {
            if (wave_type == 1) {
                sine_plotter();
            } else if (wave_type == 2) {
                cosine_plotter();
            } else if (wave_type == 3) {
                square_plotter();
            } else if (wave_type == 4) {
                sawtooth_plotter();
            } else if (wave_type == 5) {
                fourier_plotter();
            }
            return false;
        } else if ((wave_type < 1) || (wave_type > 5)) {
            std::cout << "Number must be between 1 and 5. Try again." << std::endl;
        }
    }
    return true; 
}
 

