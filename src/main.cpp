#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unistd.h>
#include <sys/wait.h>
#include <algorithm> 
#include <fcntl.h> 
#include <csignal> // DAY 5 NEW: For signal handling

using namespace std;

// --- DAY 5 NEW: Signal Handler for Ctrl+C ---
// This function catches SIGINT (Ctrl+C) and prevents the shell from dying
void handle_sigint(int sig) {
    cout << "\nmyshell> " << flush; // Print a fresh prompt instead of exiting
}

int main() {
    // Register the signal handler before the main loop starts
    signal(SIGINT, handle_sigint);

    string input;

    while (true) {
        // --- DAY 5 NEW: Zombie Cleanup ---
        // Before printing a new prompt, check if any background children died.
        // WNOHANG means "check quickly, but do not freeze if no one is dead yet."
        while (waitpid(-1, nullptr, WNOHANG) > 0) {
            // Reaping zombies silently...
        }

        cout << "myshell> ";
        
        if (!getline(cin, input)) {
            cout << endl;
            break;
        }

        if (input.empty()) continue;

        // --- DAY 1: PARSING ---
        istringstream iss(input);
        vector<string> args;
        string token;
        while (iss >> token) {
            args.push_back(token);
        }

        if (args.empty()) continue;

        // --- DAY 5 NEW: Check for Background execution "&" ---
        bool run_in_background = false;
        if (args.back() == "&") {
            run_in_background = true;
            args.pop_back(); // Remove the "&" so execvp doesn't try to run it
        }

        if (args.empty()) continue;

        // --- DAY 2: BUILT-IN COMMANDS ---
        if (args[0] == "exit") {
            cout << "Exiting myshell..." << endl;
            break; 
        }

        if (args[0] == "cd") {
            if (args.size() > 1) {
                if (chdir(args[1].c_str()) != 0) perror("cd failed");
            } else {
                cout << "cd: missing argument" << endl;
            }
            continue; 
        }

        // --- DAY 3: PIPES ---
        auto pipe_it = find(args.begin(), args.end(), "|");

        if (pipe_it != args.end()) {
            vector<string> left_args(args.begin(), pipe_it);
            vector<string> right_args(pipe_it + 1, args.end());

            vector<char*> c_left, c_right;
            for (auto& arg : left_args) c_left.push_back(const_cast<char*>(arg.c_str()));
            c_left.push_back(nullptr);
            
            for (auto& arg : right_args) c_right.push_back(const_cast<char*>(arg.c_str()));
            c_right.push_back(nullptr);

            int fd[2];
            if (pipe(fd) == -1) continue;

            pid_t pid1 = fork();
            if (pid1 == 0) {
                dup2(fd[1], STDOUT_FILENO); 
                close(fd[0]);               
                close(fd[1]);               
                execvp(c_left[0], c_left.data());
                exit(1);
            }

            pid_t pid2 = fork();
            if (pid2 == 0) {
                dup2(fd[0], STDIN_FILENO);  
                close(fd[1]);               
                close(fd[0]);               
                execvp(c_right[0], c_right.data());
                exit(1);
            }

            close(fd[0]);
            close(fd[1]);
            
            // Note: We typically don't run piped commands in the background for simple shells
            waitpid(pid1, nullptr, 0);
            waitpid(pid2, nullptr, 0);

        } else {
            // --- DAY 4 & 5: REGULAR EXECUTION, REDIRECTION, & BACKGROUND ---
            pid_t pid = fork();
            
            if (pid == 0) {
                // Check for output redirection ">"
                auto it_out = find(args.begin(), args.end(), ">");
                if (it_out != args.end() && next(it_out) != args.end()) {
                    string outfile = *next(it_out); 
                    
                    int fd_out = open(outfile.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
                    if (fd_out < 0) exit(1);
                    
                    dup2(fd_out, STDOUT_FILENO); 
                    close(fd_out);
                    
                    args.erase(it_out, it_out + 2); 
                }

                vector<char*> c_args;
                for (auto& arg : args) c_args.push_back(const_cast<char*>(arg.c_str()));
                c_args.push_back(nullptr); 

                execvp(c_args[0], c_args.data());
                perror("Command execution failed");
                exit(1); 
                
            } else if (pid > 0) {
                // If the user did NOT type '&', wait for the child as normal.
                // If they DID type '&', skip this wait block entirely!
                if (!run_in_background) {
                    int status;
                    waitpid(pid, &status, 0);
                } else {
                    cout << "[Started background process " << pid << "]" << endl;
                }
            }
        }
    }
    return 0;
}