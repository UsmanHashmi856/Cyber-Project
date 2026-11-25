Encryption and Decryption Software – Cybersecurity Project
Project Overview

The Encryption and Decryption Software is a menu-driven cryptographic application developed using C++ as part of a Cybersecurity project.

The application demonstrates fundamental cryptographic concepts by implementing multiple encryption and decryption techniques, including Caesar Cipher, Vigenère Cipher, and RSA. It also incorporates digital signatures, hashing, and a simplified HMAC mechanism to demonstrate message integrity and signature verification.

Additionally, the application uses file handling to maintain a history of cryptographic operations, allowing users to review previously generated encrypted messages, signatures, and verification results.

Objectives
Understand fundamental cryptographic techniques.
Implement symmetric and asymmetric encryption algorithms.
Explore public-key and private-key operations through RSA.
Understand digital signatures and message verification.
Demonstrate hashing and message authentication concepts.
Implement file handling to maintain operation history.
Develop a menu-driven cybersecurity application.

Technologies Used
Programming Language: C++
Cryptographic Techniques: Caesar Cipher, Vigenère Cipher, RSA
Security Concepts: Hashing, Digital Signatures, HMAC
Libraries: iostream, string, vector, fstream
File Handling: C++ Input/Output File Streams
Development Environment: Visual Studio / VS Code / Dev-C++

Key Features
1. Caesar Cipher

Implements a substitution-based encryption technique.

Encrypts alphabetic characters using a numerical shift key.
Supports decryption using the same key.
Preserves uppercase and lowercase characters.
Leaves non-alphabetic characters unchanged.
2. Vigenère Cipher

Implements a polyalphabetic substitution cipher using a keyword.

Encrypts text using a repeating keyword.
Decrypts previously encrypted messages.
Supports uppercase and lowercase alphabetic characters.
Preserves spaces and non-alphabetic characters.
3. RSA Encryption and Decryption

Implements a simplified RSA cryptographic system.

Uses two fixed prime numbers to generate the RSA modulus.
Implements public and private exponent operations.
Encrypts individual characters into numerical ciphertext.
Decrypts numerical ciphertext back into characters.
Uses modular exponentiation for RSA operations.

RSA parameters used in the project:

P = 61
Q = 53
N = 3233
Public Exponent (E) = 17
Private Exponent (D) = 2753
4. Digital Signatures

Demonstrates the basic concept of digital signatures using RSA operations.

Generates a hash of the input message.
Uses the private exponent to generate a numerical signature.
Uses the public exponent to verify the signature.
Compares the verification result with the message hash.
Displays whether the signature is valid or invalid.
5. Hashing

Implements a simple polynomial-style hash function.

Processes message characters to calculate a numerical hash.
Uses a multiplier of 131 in the hashing calculation.
Provides a basic demonstration of message hashing.
Supports the digital signature and HMAC demonstrations.
6. HMAC – Message Authentication

Implements a simplified keyed hashing mechanism.

Accepts a message and a secret key.
Combines the key and message before hashing.
Generates a numerical authentication value.
Allows users to verify an HMAC against a supplied value.
7. Operation History
Saves encryption and decryption results.
Stores generated digital signatures.
Records signature and HMAC verification results.
Uses History.txt to maintain operation history.
Allows users to view previously saved operations.


Cybersecurity Concepts Implemented
Concept	Implementation
Symmetric Encryption	Caesar and Vigenère Cipher
Asymmetric Encryption	RSA
Modular Arithmetic	RSA modular exponentiation
Hashing	Custom polynomial-style hash
Digital Signatures	RSA-based signing and verification
Message Authentication	Simplified HMAC
Data Persistence	File handling


How the Application Works
The application displays a main menu containing different cryptographic operations.
The user selects an encryption, decryption, signature, or authentication option.
The program accepts the required message, key, or signature.
The corresponding cryptographic function processes the input.
The result is displayed on the console.
The operation is saved in History.txt.
Users can access previously recorded operations through the View History option.


Application Menu
Caesar Cipher
Vigenère Cipher
RSA Encryption/Decryption
Digital Signature Generation/Verification
HMAC Generation/Verification
View History
Exit


How to Run

Requirements: C++ compiler supporting C++11 or later.

Compile using GCC:
g++ main.cpp -o CyberSecurity -std=c++11
The application creates History.txt automatically when an operation is saved.


Learning Outcomes
Understanding symmetric and asymmetric cryptography.
Practical implementation of classical substitution ciphers.
Understanding RSA key parameters and modular exponentiation.
Learning the concepts of digital signatures and verification.
Understanding message hashing and authentication.
Experience with C++ functions, strings, and file handling.

Security Note

This project is a simple demonstration of cryptographic concepts, not production-ready security software.

Caesar and Vigenère ciphers are not secure against modern cryptanalysis.
RSA uses fixed demonstration keys and encrypts only individual characters.
The custom hash function is not a cryptographically secure hash.
The simplified HMAC implementation is not a standards-compliant HMAC construction.

For real-world security applications, established cryptographic libraries and modern algorithms should be used.


Future Improvements
Integrate SHA-256 for secure message hashing.
Implement standard HMAC using a cryptographic hash.
Support complete message encryption using RSA with secure padding.
Generate RSA keys dynamically.
Implement secure key storage.
Introduce a graphical user interface.

Project: Encryption and Decryption Software
Language: C++
Category: Cybersecurity
