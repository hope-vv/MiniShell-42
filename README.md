# MiniShell

A lightweight POSIX-compliant shell implementation written in C, featuring core shell functionality including command execution, piping, I/O redirection, and built-in commands.

## Overview

MiniShell is a fully functional shell interpreter that replicates essential bash behavior. It provides an interactive command-line environment with support for command piping, input/output redirection, environment variable expansion, and quote handling. The implementation emphasizes clean architecture with modular separation between lexical analysis, parsing, execution, and built-in command modules.

## Architecture

### Core Modules

- **Parsing** (`parsing/`): Lexical analysis, syntax validation, and AST construction
  - Lexical tokenization with quote and expansion handling
  - Syntax error detection and reporting
  - Here-document processing with line-by-line input
  - Variable expansion with proper quote semantics

- **Execution** (`exec/`): Command execution pipeline
  - Process spawning and I/O redirection
  - Pipe construction and inter-process communication
  - Signal-safe execution context
  - File descriptor management

- **Built-in Commands** (`builtin/`): Shell built-ins
  - `echo` - Display text with `-n` flag support
  - `cd` - Change directory with environment updates
  - `pwd` - Print working directory
  - `env` - Display environment variables
  - `export` - Export environment variables
  - `unset` - Remove environment variables
  - `exit` - Terminate shell with exit status

- **Environment Management** (`env_pack/`): Environment variable system
  - Environment variable storage and retrieval
  - Variable export and unset operations
  - Environment synchronization

- **Utilities** (`libft/`): Custom C library
  - String manipulation functions
  - Memory-efficient string splitting
  - Common utility functions

### Data Flow

```
Input → Lexical Analysis → Parsing → AST → Execution → Output
                    ↓
            Environment Variables (Expansion)
```

## Features

### Command Execution
- Single and multi-command execution
- Proper exit status propagation
- Background process management support

### Piping and Redirection
- **Pipes**: `|` - Connect command output to input
- **Input Redirection**: `<` - Read from file
- **Output Redirection**: `>` - Write to file (overwrite)
- **Append Redirection**: `>>` - Append to file
- **Here-documents**: `<<` - Multi-line input with variable expansion

### Quote Handling
- Single quotes: Literal string interpretation (no expansion)
- Double quotes: Allows variable expansion and escape sequences
- Escape sequences within quotes

### Variable Expansion
- Environment variable substitution (`$VAR`)
- Exit status variable (`$?`)
- Proper expansion scope within quote contexts

### Signal Handling
- `SIGINT` (Ctrl+C): Clean interrupt with prompt redisplay
- `SIGQUIT` (Ctrl+\): Ignored to prevent core dumps
- Exit status code propagation (130 for SIGINT)

### Memory Management
- Garbage collector for automatic memory cleanup
- File handle tracking and cleanup
- Prevention of memory leaks during signal interrupts

## Building

### Requirements
- GCC or Clang
- GNU Readline library (`libreadline-dev` on Debian/Ubuntu)
- POSIX-compliant system

### Compilation

```bash
make              # Build minishell executable
make clean        # Remove object files
make fclean       # Remove objects and executable
make re           # Clean rebuild
```

**Compiler Flags**: `-Wall -Wextra -Werror` (strict compilation)

**Linking**: `-lreadline` (GNU Readline library)

## Usage

```bash
./minishell
```

The shell presents an interactive prompt `minishell$ ` and processes commands identically to a standard POSIX shell.

### Example Commands

```bash
# Basic command execution
echo "Hello, World!"

# Piping
ls -la | grep ".c" | wc -l

# Redirection
cat file.txt > output.txt
echo "data" >> output.txt

# Here-documents
cat << EOF
This is a here-document.
Variables like $USER are expanded.
EOF

# Environment variables
export MY_VAR="value"
echo $MY_VAR
unset MY_VAR
```

## Implementation Details

### Parsing Strategy
- **Lexical Analysis**: Character-by-character tokenization with state machine
- **Quote Processing**: Context-aware quote stripping and variable expansion
- **Syntax Validation**: Early error detection before execution

### Execution Model
- **Fork-and-Exec**: Standard Unix process creation
- **Pipe Construction**: Sequential process spawning with file descriptor chaining
- **Built-in Handling**: Separate execution path for built-in commands (no fork)

### Garbage Collection
- Reference-based memory tracking
- Single cleanup pass at exit or signal interruption
- Prevents resource leaks in signal handlers

### File Descriptor Management
- Automatic redirection establishment before command execution
- File descriptor duplication (`dup2`) for I/O redirection
- Proper cleanup and restoration of standard file descriptors

## Testing Considerations

### Edge Cases Covered
- Empty command lines
- Quote nesting and escaping
- Variable expansion in different quote contexts
- Pipe chains (3+ commands)
- Redirection combinations (input + output)
- Here-documents with variable expansion
- Signal interruption recovery
- Exit status preservation across pipes

## License

This project is provided as-is for educational purposes.
