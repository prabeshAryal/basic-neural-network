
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
```
bin/                 # Built executables (generated)
include/             # Public headers (e.g., example.h / neural net API)
lib/                 # Source implementing the neural network
scripts/             # Helper scripts (compiler.ps1)
main.c               # XOR demo / CLI entry
README.md            # This file
```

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

## Example (XOR) Demo
The current `main.c` trains a 2-3-1 network on XOR. Adjustable parameters:

```
--epochs N   Number of training epochs (default 5000)
--lr LR      Learning rate (default 0.5)
```

Example run (after build):
```
bin\neuralnet.exe --epochs 8000 --lr 0.3
```

gcc -o neuralnet main.c network.c utils.c -lm
## Building & Running
Preferred (PowerShell):
```
./scripts/compiler.ps1
```
This compiles `main.c` + `lib/example.c` and places the executable in `bin/` then runs it.

Manual GCC example (Windows PowerShell, adjust gcc path if needed):
```
gcc -g -O0 -Iinclude -o bin/neuralnet.exe main.c lib/example.c -lm
bin\neuralnet.exe
```

## Learning Resources
- [Neural Networks and Deep Learning (Book)](http://neuralnetworksanddeeplearning.com/)
- [Wikipedia: Artificial Neural Network](https://en.wikipedia.org/wiki/Artificial_neural_network)

## Next Steps / Ideas
- Add support for multiple hidden layers.
- Implement different activation functions (ReLU, tanh, leaky ReLU).
- Switch loss to cross-entropy for binary classification.
- Add mini-batch training and shuffle data each epoch.
- Implement weight saving/loading to a file.
- Add gradient checking for debugging.

## Notes
- Educational minimal implementation; not optimized.
- Extend and experiment to deepen understanding.

---

Feel free to reach out for hints or explanations, but try to implement the code yourself for maximum learning!
