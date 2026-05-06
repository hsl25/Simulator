#ifndef _FOURIER_H
#define _FOURIER_H

#include <vector>

class Sine {
    private:
        const double PI = 3.1415926;
        double frequency;
        double centre;
        double amplitude;
        double amplitude_sw;
        double amplitude_saw;
        double phase;
        double phase_radians;

        double sine_increment = (2*PI)/20000;
        double cosine_increment = (2*PI)/20000;
        double square_increment = (2*PI)/500;
        double saw_increment = (2*PI)/1000;
        double fourier_increment = (2*PI)/100;

        int wave_type;
        int swc;
        int saw_wc;
        int fourier_wc;
        std::vector<double> square_elements;
        std::vector<double> saw_elements;
        std::vector<double> fourier_cos_elements;
        std::vector<double> fourier_sin_elements;
        double fc;
        double result = 0;
        double x = 0;
        double sine_value;
        double cos_value;
        double fourier_amplitude;
        double fourier_frequency;

    public:
        bool sine_plotter();
        bool cosine_plotter();
        bool square_plotter();
        bool sawtooth_plotter();
        bool fourier_plotter();
        bool choose_wave();
};

#endif