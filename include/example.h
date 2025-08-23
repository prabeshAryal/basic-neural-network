#ifndef NEURAL_NETWORK_H
#define NEURAL_NETWORK_H

/*
 * Basic single hidden layer neural network (fully-connected) for educational use.
 * - Activation: sigmoid for hidden and output.
 * - Loss: Mean Squared Error (MSE) implemented externally when needed.
 * - Training: Simple online (per-sample) gradient descent.
 *
 * This header exposes creation, destruction, forward pass, single training step,
 * and helper utilities for printing and computing loss.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int input_size;
    int hidden_size;
    int output_size;
    double *weights_ih;      /* input -> hidden weights (row-major: input i, hidden h index = i*hidden + h) */
    double *weights_ho;      /* hidden -> output weights (row-major: hidden h, output o index = h*output + o) */
    double *hidden_bias;     /* hidden layer biases */
    double *output_bias;     /* output layer biases */
    double *hidden_layer;    /* hidden activations */
    double *output_layer;    /* output activations */
} NeuralNetwork;

/* Create a new network with given layer sizes. Returns NULL on allocation failure. */
NeuralNetwork* create_network(int input_size, int hidden_size, int output_size);

/* Free all allocated memory associated with the network (safe to call with NULL). */
void destroy_network(NeuralNetwork* nn);

/* Forward propagate a single input sample (array length = input_size). */
void forward_pass(NeuralNetwork* nn, double* input);

/* Perform one training step (online) on a single sample + target (arrays). */
void train_network(NeuralNetwork* nn, double* input, double* target, double learning_rate);

/* Print a short summary of the network structure and parameter count. */
void print_network_info(NeuralNetwork* nn);

/* Utility: Sigmoid activation (exposed for experimentation). */
double sigmoid(double x);

/* Compute Mean Squared Error for a single scalar output (helper). */
static inline double mse_scalar(double pred, double target) {
    double d = pred - target; return 0.5 * d * d; }

#endif /* NEURAL_NETWORK_H */
