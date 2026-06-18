# Custom C++ POSIX Shell

A fully functional, POSIX-compliant command-line shell engineered in C++. This project demonstrates low-level operating system concepts including process creation, synchronization, inter-process communication (IPC), and file descriptor manipulation.

## 🚀 Features

* **REPL Engine:** Continuous Read-Eval-Print Loop for parsing and executing user commands.
* **Process Management:** Utilizes `fork()`, `execvp()`, and `waitpid()` to safely clone processes and execute external binaries (e.g., `ls`, `pwd`, `grep`).
* **Built-in Commands:** Native interception and handling of state-altering commands like `cd` (using `chdir()`) and `exit`.
* **Inter-Process Communication (Pipes):** Supports piping `|` between commands by creating unidirectional data channels using `pipe()` and rewiring standard file descriptors with `dup2()`.
* **I/O Redirection:** Handles output redirection `>` by intercepting the operator, opening target files with `open()`, and overriding `STDOUT_FILENO`.
* **Background Processing:** Supports the `&` operator for background execution, utilizing `WNOHANG` for silent zombie process reaping.
* **Signal Handling:** Gracefully catches `SIGINT` (Ctrl+C) via the `signal()` API to prevent unwanted shell termination.

## 🛠️ Build and Run

This project requires a UNIX-like environment (Linux, macOS, or WSL on Windows) to access POSIX system calls.

```bash
# Clone the repository
git clone [https://github.com/YOUR_USERNAME/custom-shell.git](https://github.com/YOUR_USERNAME/custom-shell.git)
cd custom-shell

# Compile the shell
make

# Launch the shell
./myshell
