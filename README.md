
# Basic Neural Network in C (From Scratch)

This project demonstrates a simple feedforward neural network implemented in C, without using any external machine learning libraries. The goal is to help you understand the fundamentals of neural networks by building everything from scratch.

## Features
- Written entirely in C for maximum transparency
- Implements a basic feedforward neural network
- Supports one hidden layer (can be extended)
- Uses sigmoid activation function
- Includes forward and backward propagation
- Simple training loop with mean squared error loss


## Project Structure
- `main.c` — Entry point and example usage

## How It Works
1. **Initialization:**
	- Define the network architecture (input, hidden, output sizes)
	- Randomly initialize weights and biases
2. **Forward Propagation:**
	- Compute activations for each layer
3. **Backward Propagation:**
	- Calculate errors and update weights using gradient descent
4. **Training:**
	- Loop over training data, update weights, and monitor loss

## Example Usage
```c
// Example: Create a network, train on XOR data, and print results
// ...implement in main.c...
```

## Building & Running
You can compile the project using GCC or any C compiler. Example (with GCC):

```sh
# Compile
gcc -o neuralnet main.c network.c utils.c -lm

# Run
./neuralnet
```

Or use the provided Makefile/build script for convenience.

## Learning Resources
- [Neural Networks and Deep Learning (Book)](http://neuralnetworksanddeeplearning.com/)
- [Wikipedia: Artificial Neural Network](https://en.wikipedia.org/wiki/Artificial_neural_network)

## Notes
- This project is for educational purposes. For real-world applications, consider using established libraries like TensorFlow or PyTorch.
- You are encouraged to modify, extend, and experiment with the code to deepen your understanding.

---

Feel free to reach out for hints or explanations, but try to implement the code yourself for maximum learning!
