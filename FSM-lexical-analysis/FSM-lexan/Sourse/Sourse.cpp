#include <iostream>
#include <string>

enum State {
    START,
    IN_STRING,
    ESCAPE,
    OCTAL,
    END,
    ERROR
};

bool isOctalDigit(char c) {
    return c >= '0' && c <= '7';
}

bool isValidStringConstant(const std::string& input) {
    State state = START;
    int octalsRead = 0;

    for (size_t i = 0; i < input.length(); ++i) {
        char c = input[i];

        switch (state) {
        case START:
            if (c == '"') state = IN_STRING;
            else state = ERROR;
            break;

        case IN_STRING:
            if (c == '\\') {
                state = ESCAPE;
            }
            else if (c == '"') {
                if (i == input.length() - 1) {
                    state = END;
                }
                else {
                    state = ERROR;
                }
            }
            else
                state = ERROR;
            break;

        case ESCAPE:
            if (c == '"') {
                state = IN_STRING;
            }
            else if (isOctalDigit(c)) {
                state = OCTAL;
                octalsRead = 1;
            }
            else {
                state = ERROR;
            }
            break;

        case OCTAL:
            if (isOctalDigit(c)) {
                continue;
            }
            else if (c == '\\') {
                state = ESCAPE;
            }
            else {
                state = IN_STRING;
                i--; // текущий символ — часть строки, откат
            }
            break;

        case END:
            return false; // ничего не должно быть после закрывающей кавычки

        case ERROR:
            return false;
        }
    }

    return state == END;
}

int main() {
    std::string testStr;
    std::cout << "Enter string: ";
    std::getline(std::cin, testStr);

    if (isValidStringConstant(testStr)) {
        std::cout << "Valid.\n";
    }
    else {
        std::cout << "Invalid.\n";
    }

    return 0;
}
