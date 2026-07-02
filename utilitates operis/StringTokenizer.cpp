using namespace std;

#include <iostream>
#include <string>


class StringTokenizer {

private:
    std::string str;
    std::string delim;
    size_t pos;

public:
    StringTokenizer(const std::string& s, const std::string& d)
        : str(s), delim(d), pos(0) {}

    bool hasMoreTokens() {
        return pos < str.length();
    }

    std::string nextToken() {
        if (!hasMoreTokens()) return "";

        // Skip leading delimiters
        size_t start = str.find_first_not_of(delim, pos);
        if (start == std::string::npos) {
            pos = str.length();
            return "";
        }

        // Find end of token
        size_t end = str.find_first_of(delim, start);
        if (end == std::string::npos) {
            pos = str.length();
            return str.substr(start);
        }

        pos = end;
        return str.substr(start, end - start);
    }
};
