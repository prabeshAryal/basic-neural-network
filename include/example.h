#ifndef NEURAL_NETWORK_H
#define NEURAL_NETWORK_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int input_size;
    int hidden_size;
    int output_size;
    double *weights_ih; // input to hidden
    double *weights_ho; // hidden to output
    double *hidden_bias;
    double *output_bias;
    double *hidden_layer;
    double *output_layer;
} NeuralNetwork;

// Function declarations
NeuralNetwork* create_network(int input_size, int hidden_size, int output_size);
void destroy_network(NeuralNetwork* nn);
double sigmoid(double x);
void forward_pass(NeuralNetwork* nn, double* input);
void train_network(NeuralNetwork* nn, double* input, double* target, double learning_rate);
void print_network_info(NeuralNetwork* nn);

#endif // NEURAL_NETWORK_H
