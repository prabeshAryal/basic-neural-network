/* main.c - Simple XOR training using a 2-3-1 neural network */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "include/example.h"

static void usage(const char *prog) {
    printf("Usage: %s [--epochs N] [--lr LR]\n", prog);
    printf("  --epochs N   Number of training epochs (default 5000)\n");
    printf("  --lr LR      Learning rate (default 0.5)\n");
}

int main(int argc, char **argv) {
    int epochs = 5000;
    double lr = 0.5;
    for (int a = 1; a < argc; ++a) {
        if (strcmp(argv[a], "--epochs") == 0 && a + 1 < argc) {
            epochs = atoi(argv[++a]);
        } else if (strcmp(argv[a], "--lr") == 0 && a + 1 < argc) {
            lr = atof(argv[++a]);
        } else if (strcmp(argv[a], "--help") == 0 || strcmp(argv[a], "-h") == 0) {
            usage(argv[0]);
            return 0;
        } else {
            printf("Unknown argument: %s\n", argv[a]);
            usage(argv[0]);
            return 1;
        }
    }

    if (epochs <= 0) { printf("Epochs must be > 0\n"); return 1; }
    if (lr <= 0.0) { printf("Learning rate must be > 0\n"); return 1; }

    srand((unsigned)time(NULL));
    printf("Basic Neural Network in C\n");
    printf("========================\n\n");

    NeuralNetwork* nn = create_network(2, 3, 1);
    if (!nn) { fprintf(stderr, "Allocation failure creating network\n"); return 1; }

    print_network_info(nn);
    printf("Epochs: %d, Learning Rate: %.4f\n\n", epochs, lr);

    double inputs[4][2] = {{0,0},{0,1},{1,0},{1,1}};
    double targets[4][1] = {{0},{1},{1},{0}};

    printf("Training on XOR...\n");
    for (int epoch = 1; epoch <= epochs; epoch++) {
        for (int i = 0; i < 4; i++) {
            train_network(nn, inputs[i], targets[i], lr);
        }
        if (epoch == 1 || epoch % (epochs/5 == 0 ? 1000 : epochs/5) == 0 || epoch == epochs) {
            double total_error = 0.0;
            for (int i = 0; i < 4; i++) {
                forward_pass(nn, inputs[i]);
                total_error += mse_scalar(nn->output_layer[0], targets[i][0]);
            }
            printf("Epoch %5d | Avg Loss: %.6f\n", epoch, total_error / 4.0);
        }
    }

    printf("\nTesting trained network:\n");
    for (int i = 0; i < 4; i++) {
        forward_pass(nn, inputs[i]);
        printf("Input: [%.0f, %.0f] -> Output: %.6f (Target: %.0f)\n", inputs[i][0], inputs[i][1], nn->output_layer[0], targets[i][0]);
    }

    destroy_network(nn);
    printf("\nDone.\n");
    return 0;
}