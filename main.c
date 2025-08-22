#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "include/example.h"

int main(void) {
    srand(time(NULL));
    
    printf("Basic Neural Network in C\n");
    printf("========================\n\n");
    
    // Create a simple 2-3-1 network (2 inputs, 3 hidden, 1 output)
    NeuralNetwork* nn = create_network(2, 3, 1);
    if (!nn) {
        printf("Failed to create neural network!\n");
        return 1;
    }
    
    print_network_info(nn);
    printf("\n");
    
    // Simple XOR training data
    double inputs[4][2] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
    double targets[4][1] = {{0}, {1}, {1}, {0}};
    
    printf("Training on XOR problem...\n");
    
    // Training loop
    for (int epoch = 0; epoch < 5000; epoch++) {
        for (int i = 0; i < 4; i++) {
            train_network(nn, inputs[i], targets[i], 0.5);
        }
        
        // Print progress every 1000 epochs
        if (epoch % 1000 == 0) {
            double total_error = 0.0;
            for (int i = 0; i < 4; i++) {
                forward_pass(nn, inputs[i]);
                double error = targets[i][0] - nn->output_layer[0];
                total_error += error * error;
            }
            printf("Epoch %d, Error: %.6f\n", epoch, total_error / 4.0);
        }
    }
    
    printf("\nTesting trained network:\n");
    for (int i = 0; i < 4; i++) {
        forward_pass(nn, inputs[i]);
        printf("Input: [%.0f, %.0f] -> Output: %.6f (Target: %.0f)\n", 
               inputs[i][0], inputs[i][1], nn->output_layer[0], targets[i][0]);
    }
    
    destroy_network(nn);
    printf("\nNeural network training complete!\n");
    
    return 0;
}