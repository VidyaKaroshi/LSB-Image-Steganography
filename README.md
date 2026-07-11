# 🔐 Steganography Tool in C

A command-line application developed in C that securely hides and extracts secret text messages inside 24-bit BMP images using the Least Significant Bit (LSB) steganography technique. The tool provides separate encoding and decoding modes, along with password protection and input validation for secure and reliable operation.

---

## 🚀 Features

- Hide text messages inside BMP images
- Extract hidden messages from encoded images
- Password-protected decoding
- Supports 24-bit BMP files
- Command-line interface (CLI)
- Input file validation
- Bit-level data embedding using LSB
- Robust error handling

---

## 🛠️ Tech Stack

- Language: C
- Concepts: File Handling, Bitwise Operations, Memory Management
- Tools: GCC, Makefile, Linux Terminal

---

## 📁 Project Overview

The application works in two modes:

### 🔹 Encode Mode (`-e`)
- Reads a BMP image and a secret text file.
- Embeds the secret message into the image using LSB encoding.
- Creates a new encoded BMP image containing the hidden message.

### 🔹 Decode Mode (`-d`)
- Reads the encoded BMP image.
- Verifies the password.
- Extracts and displays the hidden message.

---

## ⚙️ Build the Project

Using Makefile:

```bash
make
```

Or compile manually:

```bash
gcc *.c -o steganography
```

---

## ▶️ Usage

### Encode

```bash
./steganography -e input.bmp secret.txt output.bmp
```

### Decode

```bash
./steganography -d output.bmp
```

---

## 📚 Key Concepts Implemented

- Least Significant Bit (LSB) Encoding
- Bit Manipulation
- File I/O Operations
- Command-Line Argument Processing
- Password Authentication
- Error Handling

---

## 💡 What I Learned

Through this project, I gained practical experience in:

- Developing CLI applications in C
- Working with binary files
- Implementing steganography techniques
- Using bitwise operators for data encoding
- Designing modular and reusable code
- Handling file validation and runtime errors

---

## 🔮 Future Improvements

- Support additional image formats (PNG)
- Encrypt messages before embedding
- Hide multiple files
- Add a graphical user interface (GUI)
- Improve password security

---

## 👩‍💻 Author

Vidya Karoshi

If you found this project interesting, feel free to ⭐ the repository!