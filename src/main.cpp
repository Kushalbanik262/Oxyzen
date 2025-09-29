#include <fstream>
#include<iostream>
#include <optional>
#include <sstream>
#include<string>
#include <vector>
#include "Tokenizer/Tokenization.h"


// Get if next token is integer literal
bool nextTokenIntLit(int idx,std:: vector<Token> tokens)
{
         return idx + 1 < tokens.size() &&
                tokens[idx + 1].type == TokenType::int_lit &&
                idx + 2 < tokens.size() &&
                tokens[idx + 2].type == TokenType::semi;
}

// Convert every token to assembly
std::string tokens_to_asm(const std::vector<Token>& tokens)
{
    std::stringstream output;
    output << "global_start\n_start:\n";
    for (int i=0;i<tokens.size();i++)
    {
        const Token& t = tokens[i];
        switch (t.type)
        {
            case TokenType::exit:
                {
                    if (nextTokenIntLit(i,tokens)) // check if next token is `integer Literal`
                    {
                        output << "   mov rax, 60\n";
                        output << "   mov rdi, " << tokens[i+1].value.value() << "\n";
                        output << "   syscall";
                    }
                }
        }
    }
    return output.str();
}


int main(int argc, char* argv[]) {
    if(argc != 2){
        std::cerr<<"Invalid number of arguments"<<std::endl;
        std::cerr<<"oxy <input.oxy>" <<std::endl;
        return EXIT_FAILURE;
    }
    std::string contents;
    {
        std::stringstream contents_stream;
        std::fstream input(argv[1], std::ios::in);
        contents_stream << input.rdbuf();
        contents = contents_stream.str();
    }
    Tokenizer tokenizer(std::move(contents));

    std::vector<Token> tokens = tokenizer.tokenize();

    for (const auto& token : tokens)
    {
        if (token.value)
        {
            std::cout  <<"Token:" << token.type<< " | " << *token.value <<std::endl ;
        }
        else
        {
            std::cout << "Token Identifier: " << token.type << std::endl;
        }
    }
    std::cout << "\n";
    std::cout << tokens_to_asm(tokens) << std::endl;

    {
        std::fstream file("./out.asm", std::ios::out);
        file << tokens_to_asm(tokens);
    }

    system("nasm -felf64 out.asm");
    system("ld -o out out.o");

    return EXIT_SUCCESS;
}