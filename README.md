# Code Morse

A bi-directional Morse code translator server built in C using the Mongoose networking library.

## Description

This project implements a web server that provides a Morse code translation service. It can translate text to Morse code and Morse code to text. The server serves a web interface for easy interaction.

## Prerequisites

- GCC (GNU Compiler Collection)
- Make

## Building

To build the project, run the following command in the project root:

```bash
make
```

This will compile the source files and generate the `serveur_morse` executable.

## Running

Start the server with:

```bash
./serveur_morse
```

The server will start listening on port 8000.

## Usage

Open your web browser and navigate to:

http://localhost:8000

You will see the web interface where you can enter text or Morse code for translation.

## Cleaning Up

To remove build artifacts, run:

```bash
make clean
```
