#include "../include/example.h"

// Sigmoid activation function
double sigmoid(double x) {
    return 1.0 / (1.0 + exp(-x));
}

// Create a new neural network
NeuralNetwork* create_network(int input_size, int hidden_size, int output_size) {
    NeuralNetwork* nn = malloc(sizeof(NeuralNetwork));
    if (!nn) return NULL;
    
    nn->input_size = input_size;
    nn->hidden_size = hidden_size;
    nn->output_size = output_size;
    
    // Allocate memory for weights and biases
    nn->weights_ih = malloc(input_size * hidden_size * sizeof(double));
    nn->weights_ho = malloc(hidden_size * output_size * sizeof(double));
    nn->hidden_bias = malloc(hidden_size * sizeof(double));
    nn->output_bias = malloc(output_size * sizeof(double));
    nn->hidden_layer = malloc(hidden_size * sizeof(double));
    nn->output_layer = malloc(output_size * sizeof(double));
    
    // Initialize weights randomly between -1 and 1
    for (int i = 0; i < input_size * hidden_size; i++) {
        nn->weights_ih[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    }
    for (int i = 0; i < hidden_size * output_size; i++) {
        nn->weights_ho[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    }
    
    // Initialize biases to zero
    for (int i = 0; i < hidden_size; i++) {
        nn->hidden_bias[i] = 0.0;
    }
    for (int i = 0; i < output_size; i++) {
        nn->output_bias[i] = 0.0;
    }
    
    return nn;
}

// Clean up neural network memory
void destroy_network(NeuralNetwork* nn) {
    if (nn) {
        free(nn->weights_ih);
        free(nn->weights_ho);
        free(nn->hidden_bias);
        free(nn->output_bias);
        free(nn->hidden_layer);
        free(nn->output_layer);
        free(nn);
    }
}

// Forward pass through the network (single sample)
void forward_pass(NeuralNetwork* nn, double* input) {
    // Hidden layer: z = x * W + b   (we store W as input-major: i * hidden + h)
    for (int h = 0; h < nn->hidden_size; h++) {
        double sum = nn->hidden_bias[h];
        for (int i = 0; i < nn->input_size; i++) {
            sum += input[i] * nn->weights_ih[i * nn->hidden_size + h];
        }
        nn->hidden_layer[h] = sigmoid(sum);
    }
    // Output layer: y = h * W + b (W stored as hidden-major: h * output + o)
    for (int o = 0; o < nn->output_size; o++) {
        double sum = nn->output_bias[o];
        for (int h = 0; h < nn->hidden_size; h++) {
            sum += nn->hidden_layer[h] * nn->weights_ho[h * nn->output_size + o];
        }
        nn->output_layer[o] = sigmoid(sum);
    }
}

// Simple training with gradient descent (online, one sample)
void train_network(NeuralNetwork* nn, double* input, double* target, double learning_rate) {
    // Forward pass
    forward_pass(nn, input);
    
    // Calculate output error and gradients
    double* output_error = malloc(nn->output_size * sizeof(double));
    for (int o = 0; o < nn->output_size; o++) {
        double output = nn->output_layer[o];
        output_error[o] = (target[o] - output) * output * (1.0 - output);
    }
    
    // Calculate hidden layer error
    double* hidden_error = malloc(nn->hidden_size * sizeof(double));
    for (int h = 0; h < nn->hidden_size; h++) {
        double error = 0.0;
        for (int o = 0; o < nn->output_size; o++) {
            error += output_error[o] * nn->weights_ho[h * nn->output_size + o];
        }
        hidden_error[h] = error * nn->hidden_layer[h] * (1.0 - nn->hidden_layer[h]);
    }
    
    // Update output weights and biases (gradient ascent on error derivative; sign chosen for learning direction)
    for (int h = 0; h < nn->hidden_size; h++) {
        for (int o = 0; o < nn->output_size; o++) {
            nn->weights_ho[h * nn->output_size + o] += learning_rate * output_error[o] * nn->hidden_layer[h];
        }
    }
    for (int o = 0; o < nn->output_size; o++) {
        nn->output_bias[o] += learning_rate * output_error[o];
    }
    
    // Update hidden weights and biases
    for (int i = 0; i < nn->input_size; i++) {
        for (int h = 0; h < nn->hidden_size; h++) {
            nn->weights_ih[i * nn->hidden_size + h] += learning_rate * hidden_error[h] * input[i];
        }
    }
    for (int h = 0; h < nn->hidden_size; h++) {
        nn->hidden_bias[h] += learning_rate * hidden_error[h];
    }
    
    free(output_error);
    free(hidden_error);
}

// Print network information
void print_network_info(NeuralNetwork* nn) {
    printf("Neural Network Info:\n");
    printf("  Input size: %d\n", nn->input_size);
    printf("  Hidden size: %d\n", nn->hidden_size);
    printf("  Output size: %d\n", nn->output_size);
    printf("  Total parameters: %d\n", 
           (nn->input_size * nn->hidden_size) + 
           (nn->hidden_size * nn->output_size) + 
           nn->hidden_size + nn->output_size);
}
