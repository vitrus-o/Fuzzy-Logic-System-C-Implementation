# Fuzzy-Logic-System-C++-Implementation

This project is a C++ implementation of a fuzzy logic system, directly based on the research:

**[Jackfruit Phytophthora Palmivora (Butler) Disease Recognizer Using Mamdani Fuzzy Logic](https://www.researchgate.net/publication/335570117_Jackfruit_Phytophthora_Palmivora_Butler_Disease_Recognizer_Using_Mamdani_Fuzzy_Logic)**

Most of the fuzzy logic structure, sets, and rules in this code are defined according to the methodology and specifications described in the referenced research. The system demonstrates how Mamdani fuzzy inference can be applied for disease recognition in jackfruit, using masked region and variance as input features.

## Features

- Triangular membership functions for input and output sets
- Mamdani fuzzy inference engine
- Centroid defuzzification
- Classification output based on fuzzy rules

## Usage

Compile and run the program, providing `MaskedRegion` and `Variance` as inputs:

```sh
g++ fuzzy_classifier.cpp -o fuzzy_classifier
fuzzy_classifier <MaskedRegion> <Variance>

# or if you prefer without arguments

fuzzy_classifier
Enter MaskedRegion (0-100): <MaskedRegion>
Enter Variance (0-300): <Variance>
```

## Reference

- [Jackfruit Phytophthora Palmivora (Butler) Disease Recognizer Using Mamdani Fuzzy Logic](https://www.researchgate.net/publication/335570117_Jackfruit_Phytophthora_Palmivora_Butler_Disease_Recognizer_Using_Mamdani_Fuzzy_Logic) by Jonah Flor Orano, Elmer Maravillas, Chris Jordan Aliac, and Jannie Fleur Orano

---
This repository is for educational and research purposes, demonstrating fuzzy logic concepts in C++.