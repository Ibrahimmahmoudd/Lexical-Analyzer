#include <bits/stdc++.h>
using namespace std;

enum TokenType {
    SEMICOLON,IF,THEN,ELSE,END,REPEAT,UNTIL,IDENTIFIER,
    ASSIGN,READ,WRITE,LESSTHAN,EQUAL,PLUS,MINUS,
    MULT,DIV,OPENBRACKET,CLOSEDBRACKET,NUMBER,ENDFILE, ERROR
};
struct TokenRecord {
    string value;
    TokenType type;
};
TokenType CheckKeyword(string word){
    string lower_word = "";
    for (char c : word) {
        lower_word += tolower(c); //convert to lower case to handle case insensitivity
    }
    if (lower_word == "if") return IF;
    if (lower_word == "then") return THEN;
    if (lower_word == "else") return ELSE;
    if (lower_word == "end") return END;
    if (lower_word == "repeat") return REPEAT;
    if (lower_word == "until") return UNTIL;
    if (lower_word == "read") return READ;
    if (lower_word == "write") return WRITE;
    return IDENTIFIER;
}
TokenType CheckSymbol(char symbol){
    switch (symbol) {
        case ';': return SEMICOLON;
        case '<': return LESSTHAN;
        case '=': return EQUAL;
        case '+': return PLUS;
        case '-': return MINUS;
        case '*': return MULT;
        case '/': return DIV;
        case '(': return OPENBRACKET;
        case ')': return CLOSEDBRACKET;
        default: return ERROR;
    }
}
string ScanNumber(ifstream& file, char firstChar, TokenType& outType){
    string num = string(1, firstChar);
    char nextChar;
    outType = NUMBER; // Default to number
    while (file.get(nextChar)) {
        if (isdigit(nextChar))
            num += nextChar;
        else if (isalpha(nextChar) || nextChar == '.') {
            // Illegal character in number (e, E, or decimal point)
            num += nextChar;
            outType = ERROR;
        }
        else {
            file.unget(); // return non digit character back into the stream
            break;
        }
    }
    return num;
}
string ScanIdentifier(ifstream& file, char firstChar, TokenType& outType){
    string id = string(1, firstChar);
    char nextChar;
    outType = IDENTIFIER; // Default to identifier
    while (file.get(nextChar)) {
        if (isalpha(nextChar))
            id += nextChar;
        else if (isdigit(nextChar)) {
        // Illegal character in identifier
        id += nextChar;
        outType = ERROR;
        }
        else {
            file.unget(); // return non letter character back into the stream
            break;
        }
    }
    return id;
}
TokenRecord GetToken(ifstream& file){
    TokenRecord currentToken;
    currentToken.type = ENDFILE;
    char c;
    while (file.get(c)) {   // ignore spaces and new lines
        if (c == ' ' || c == '\n' || c == '\t' || c == '\r') {
            continue;
        }
        if (c == '{') {     // ignore comments
            while (file.get(c)) {
                if (c == '}')
                    break;
            }
            continue;
        }
        if (isalpha(c)) {
            TokenType type;
            currentToken.value = ScanIdentifier(file, c,type);
            if (type == ERROR) {
                currentToken.type = ERROR;
            } else {
                currentToken.type = CheckKeyword(currentToken.value);
            }
            return currentToken;
            return currentToken;
        }
        else if (isdigit(c)) {
            TokenType type;
            currentToken.value = ScanNumber(file, c,type);
            currentToken.type = type;
            return currentToken;
        }
        else {
            if (c == ':') {     // handle assign operator
                char nextC;
                if (file.get(nextC)) {
                    if (nextC == '=') {
                        currentToken.value = ":=";
                        currentToken.type = ASSIGN;
                    } else {
                        file.unget(); // typing error
                        currentToken.value = ":";
                        currentToken.type = ERROR;
                    }
                } else {
                    currentToken.value = ":";
                    currentToken.type = ERROR;
                }
            } else {
                currentToken.value = string(1, c);
                currentToken.type = CheckSymbol(c);
            }
            return currentToken;
        }
    }
    return currentToken;
}
string tokenNames[] = { // mapping enumerable integer values to their respective token types
    "SEMICOLON", "IF", "THEN", "ELSE", "END", "REPEAT", "UNTIL", "IDENTIFIER",
    "ASSIGN", "READ", "WRITE", "LESSTHAN", "EQUAL", "PLUS", "MINUS",
    "MULT", "DIV", "OPENBRACKET", "CLOSEDBRACKET", "NUMBER", "ENDFILE", "ERROR"
};
int main() {
    ifstream inputFile("input.txt");
    ofstream fileout("tokens.txt");
    if (!inputFile.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    while (true) {
        TokenRecord token = GetToken(inputFile);
        if (token.type == ENDFILE) {
            break;
        }
        fileout << token.value << " , " << tokenNames[token.type] << endl;
    }
    inputFile.close();
    fileout.close();
    return 0;
}
