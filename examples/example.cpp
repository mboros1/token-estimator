#include <iostream>
#include <string>
#include <chrono>
#include "token_est.h"

using namespace token_est;

int main() {
    // Create tokenizer instance
    TokenEstimator tokenizer;
    
    // Test strings
    std::string text1 = "Hello, world!";
    std::string text2 = "This is a longer text example for token counting. It should demonstrate the tokenizer's accuracy compared to OpenAI's tiktoken library.";
    std::string text3 = "Special chars: @#$%^&*()";
    
    std::cout << "Token Estimator Library Example\n";
    std::cout << "================================\n\n";
    
    // Basic token counting
    std::cout << "1. Basic Token Counting:\n";
    std::cout << "Text: \"" << text1 << "\"\n";
    std::cout << "Tokens: " << tokenizer.count_tokens(text1) << "\n\n";
    
    // Longer text
    std::cout << "2. Longer Text:\n";
    std::cout << "Text: \"" << text2 << "\"\n";
    std::cout << "Tokens: " << tokenizer.count_tokens(text2) << "\n\n";
    
    // Special characters
    std::cout << "3. Special Characters:\n";
    std::cout << "Text: \"" << text3 << "\"\n";
    std::cout << "Tokens: " << tokenizer.count_tokens(text3) << "\n\n";
    
    // Encoding/Decoding example
    std::cout << "4. Encoding/Decoding:\n";
    std::string sample = "OpenAI GPT";
    auto tokens = tokenizer.encode(sample);
    std::string decoded = tokenizer.decode(tokens);
    
    std::cout << "Original: \"" << sample << "\"\n";
    std::cout << "Tokens: [";
    for (size_t i = 0; i < tokens.size(); ++i) {
        std::cout << tokens[i];
        if (i < tokens.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";
    std::cout << "Decoded: \"" << decoded << "\"\n";
    std::cout << "Match: " << (sample == decoded ? "✓" : "✗") << "\n\n";
    
    // Performance demonstration
    std::cout << "5. Performance Test:\n";
    std::string large_text = "";
    for (int i = 0; i < 1000; ++i) {
        large_text += "This is sentence number " + std::to_string(i) + ". ";
    }
    
    auto start = std::chrono::high_resolution_clock::now();
    size_t token_count = tokenizer.count_tokens(large_text);
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    std::cout << "Large text (" << large_text.length() << " chars)\n";
    std::cout << "Token count: " << token_count << "\n";
    std::cout << "Time: " << duration.count() << " μs\n";
    std::cout << "Rate: ~" << (large_text.length() * 1000000) / duration.count() << " chars/sec\n";
    
    return 0;
}