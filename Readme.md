# SmartText Editor

A command-line text editor developed in C++ using Object-Oriented Programming (OOP) principles and file handling concepts. The editor provides essential text editing operations such as creating, loading, editing, saving, copying, moving, replacing, undoing, and redoing text through an interactive command-line interface.

---

## Features

- Create and edit text files
- Open existing text files
- Save files with a custom or existing filename
- Insert text at any line
- Delete one or multiple lines
- Copy and move lines within the document
- Replace words or phrases in a selected range
- Undo and Redo support
- Automatic detection of unsaved changes
- Save confirmation before exiting
- Optional line numbering while displaying the document
- Interactive command-based interface

---

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- File Handling
- Standard Template Library (STL)
- Stack (Undo/Redo implementation)

---

## Available Commands

| Command | Description |
|---------|-------------|
| `h`                 | Display help menu |
| `g <filename>`      | Open an existing file |
| `a [N]`             | Add text after line N |
| `t [M] [N]`         | Display document or selected lines |
| `d M [N]`           | Delete one or more lines |
| `m M [N] L`         | Move selected lines |
| `c M [N] L`         | Copy selected lines |
| `r M [N] /old/new/` | Replace text |
| `u`                 | Undo last operation |
| `y`                 | Redo last undone operation |
| `s [filename]`      | Save file |
| `q`                 | Quit editor (warns if changes are unsaved) |
| `x [filename]`      | Save and exit |

---

## Project Structure

```
SmartText-Editor/
│── text_editor.cc      # Main program and command handling
│── document.cc         # Text editor implementation
│── document.h          # Class declarations
│── README.md           # Project documentation
│── test.txt            # Sample text file
```

---

## How to Compile

```bash
g++ text_editor.cc document.cc -o editor
```

## Run

```bash
./editor
```

Windows:

```bash
.\editor.exe
```

---

## Example Workflow

```text
g test.txt
a
Hello
World
Ctrl + Z

t

s

q
```

---