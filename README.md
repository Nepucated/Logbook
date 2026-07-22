# LogBook – Test Task

Logbook is a test task that implements multi‑threaded message logging to a file.

Features:
- Simple message importance system with three importance levels (`LOW`, `MID`, `HIGH`).
- Shared library providing a write‑to‑file API.
- A demonstration executable that reads user input from the console and passes the data to a separate writer thread.

## How to Use

- All built files are placed in the `build/` directory.
- Start the program with:
  ```sh
  ./build/mainproc <logfile_name>
  ``` 
- Optionally set the minimum importance level threshold. Messages below this threshold will not be saved. 
  Available levels: `LOW`, `MID`, `HIGH`.  
  **Note**: The default threshold is `MID`.  
  Example with explicit level:
```sh
    ./build/mainproc <logfile_name> --level LOW
``` 
- When the program starts:
  - 1. You see a message in the console:
  ```sh
    Logger starter. Current importance level: [HIGH].
    Enter massage. Type 'quit' to exit.
  ```
  - 2. Type a message and press Enter. The log file will contain something like:
  ```sh
    [MID] [2026-07-22 18:34:38] Hello, World!
  ```
  - 3. Optionally, you can specify a message importance level at the beginning of your input using (`[HIGH]`, `[MID]` or `[LOW]`)  
  Example:  
  Input: `[HIGH] Hello, World!`  
  Log file output: `[HIGH] [2026-07-22 18:42:40] Hello, World!`

  - **Important notes:**  
  1. Levels are compared as: `LOW` < `MID` < `HIGH`.  
  2. Messages without an explicit level are treated as `MID`.  
  3. No notification is given when a message is filtered out.  
  4. The shared library (`liblb.so`) must be in the same directory as the `mainproc` executable.  

# How to build it
- In the project root, use the provided Makefile:
```sh
    make all          # Build both the shared library and the executable
    make clean        # Remove all files in build/
    make build_lib    # Build only the shared library
    make build_exec   # Build only the executable (requires the library in build/)
```
  After a successful build, everything you need will be located in the `build/` directory.