# Token Estimator Library

A fast, lightweight C++ tokenizer that approximates OpenAI's tiktoken (cl100k_base encoding) for GPT-3.5 and GPT-4.

## Amalgamated Distribution Philosophy

Following the **simdjson** approach, this library provides an **amalgamated distribution** consisting of just two files:
- `token_est.h` - Complete header with all APIs
- `token_est.cpp` - Complete implementation with embedded vocabulary data

### Why Amalgamated?

✅ **Simple integration** - No library building required  
✅ **No dependency management** - Everything bundled  
✅ **Fast compilation** - Optimized single compilation unit  
✅ **Easy distribution** - Just include 2 files  
✅ **Self-contained** - No external dependencies

This is different from other approaches like:
- Installing system packages (`apt install libpackage-dev`)
- Using package managers (Conan, vcpkg)
- Building from source with CMake
- Git submodules

## Features

- **Fast token counting** - ~10μs per 1k characters
- **High accuracy** - Within 1-3% of Python tiktoken
- **Thread-safe** - Lazy vocabulary initialization
- **Easy to integrate** - Simple C++ API

## Quick Start

```cpp
#include "token_est.h"
using namespace token_est;

TokenEstimator tokenizer;
size_t count = tokenizer.count_tokens("Hello, world!");
```

## API

### Core Methods

- `count_tokens(text)` - Fast token counting (main use case)
- `encode(text)` - Convert text to token IDs  
- `decode(tokens)` - Convert token IDs back to text

### Example Usage

```cpp
token_est::TokenEstimator tokenizer;

// Count tokens
size_t tokens = tokenizer.count_tokens("Your text here");

// Full encoding/decoding
std::vector<int> token_ids = tokenizer.encode("Hello world");
std::string decoded = tokenizer.decode(token_ids);
```

## Integration Examples

### Direct Source Compilation (Recommended)

The simplest way to use this library - just compile the source directly with your project:

```bash
# Compile your program with token_est.cpp
g++ -std=c++11 -O3 your_program.cpp token_est.cpp -o your_program
```

```cpp
// your_program.cpp
#include <iostream>
#include "token_est.h"

int main() {
    token_est::TokenEstimator tokenizer;
    
    std::string text = "Count tokens in this text!";
    size_t count = tokenizer.count_tokens(text);
    
    std::cout << "Text: " << text << std::endl;
    std::cout << "Tokens: " << count << std::endl;
    
    return 0;
}
```

### Using Make (Optional)

If you prefer to build a library first:

```bash
# Build static library
make

# Build and run example
make example
./examples/example
```

### Manual Library Build

```bash
# Compile the source
g++ -std=c++11 -O3 -c token_est.cpp -o token_est.o

# Create static library
ar rcs libtoken_est.a token_est.o

# Link with your program
g++ -std=c++11 -O3 your_program.cpp -L. -ltoken_est -o your_program
```

### Integration into Existing Projects

To add token estimation to your existing C++ project:

1. **Copy two files** into your project:
   - `token_est.h`
   - `token_est.cpp`

2. **Add to your build system**:
   ```cmake
   # CMakeLists.txt
   add_executable(your_app main.cpp token_est.cpp)
   ```
   
   ```makefile
   # Makefile
   your_app: main.cpp token_est.cpp
       g++ -std=c++11 -O3 main.cpp token_est.cpp -o your_app
   ```

3. **Include and use**:
   ```cpp
   #include "token_est.h"
   using namespace token_est;
   
   TokenEstimator tokenizer;
   size_t tokens = tokenizer.count_tokens("Hello world");
   ```

## Accuracy & Limitations

This implementation uses a simplified greedy longest-match algorithm instead of full BPE. It's designed for:

✅ **Good for:**
- Document chunking for LLM context windows
- API cost estimation  
- Progress indicators
- Performance-critical applications

⚠️ **Limitations:**
- Not 100% exact (typically 1-3% difference from tiktoken)
- Some edge cases with special characters may tokenize differently
- Greedy matching vs proper BPE merge priorities

For exact tokenization, use the official Python tiktoken library.

## File Structure

```
token-estimater/
├── token_est.h          # Complete API header
├── token_est.cpp        # Complete implementation + vocab data
├── examples/
│   └── example.cpp      # Usage examples
├── Makefile            # Optional build system
└── README.md           # This file
```

## License

This library uses the same cl100k_base vocabulary as OpenAI's tiktoken. Check OpenAI's licensing for vocabulary usage terms.