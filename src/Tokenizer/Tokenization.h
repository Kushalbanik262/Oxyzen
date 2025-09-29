//
// Created by KUSHAL on 29-09-2025.
//

#pragma once
#include<string>


enum class TokenType{_return, int_lit, semi, exit};

// Overloading to print TokenType
std::ostream& operator<<(std::ostream& os, const TokenType& t)
{
    switch(t)
    {
    case TokenType::_return: return os << "return";
    case TokenType::int_lit: return os << "int_lit";
    case TokenType::semi: return os << "semi";
    case TokenType::exit: return os << "exit";
    }
    throw std::runtime_error("unrecognized token type");
}

struct Token
{
    TokenType type;
    std::optional<std::string> value;
};



// Tokenization class

class Tokenizer
{
    public:
        inline explicit Tokenizer(const std::string& fileSrc) : m_fileSrc(std::move(fileSrc)){}

        inline std::vector<Token> tokenize()
        {
            std::vector<Token> tokens;
            while (peek().has_value())
            {
                if (std::isalpha(peek().value()))
                {
                    std::string buf;
                    while(peek().has_value() && std::isalnum(peek().value()))
                    {
                        buf.push_back(consume());
                    }
                    if (buf == "exit")
                    {
                        tokens.push_back(Token(TokenType::exit));
                    }
                    else if (buf == "return")
                    {
                        tokens.push_back({.type = TokenType::_return});
                    }
                    else
                    {
                        std::cerr << "[TOKEN] : Unsupported Token Type! { "<< buf <<" }"<< std::endl;
                        exit(EXIT_FAILURE);
                    }
                }
                else if (std::isdigit(peek().value())) // Set the value for the return token type for now
                {
                    int val = 0;
                    while (peek().has_value() && std::isdigit(peek().value()))
                    {
                        val = 10 * val + (consume() - '0');
                    }
                    tokens.push_back({.type = TokenType::int_lit, .value = std::to_string(val)});
                }
                else if (peek().value() == ';')
                {
                    tokens.push_back({.type = TokenType::semi});
                    consume();
                }
                else if (std::isspace(peek().value()))
                {
                    consume();
                    // In case space is there just skip it for now
                }
                else
                {
                    std::cerr << "[TOKEN] : Unsupported Token Type! { " << *peek() <<" }"<< std::endl;
                    exit(EXIT_FAILURE);
                }
            }
            return tokens;
        }

    private:
      // Standard Peek method
       [[nodiscard]] std::optional<char> peek(int ahead = 0) const // Give Warning if Return value is not used
        {
            if (m_index + ahead >= m_fileSrc.length())
            {
                return {};
            }
            return m_fileSrc.at(m_index);
        }

        // Consume Method
        char consume(){
           if (m_index >= m_fileSrc.length())
           {
               throw std::runtime_error("[FILE] : string out of bounds");
           }
           return m_fileSrc.at(m_index++);
       }
        // Main FileSource
        const std::string m_fileSrc;
        int m_index = 0;
};