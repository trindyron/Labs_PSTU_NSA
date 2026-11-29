#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

const int MAXLINE = 256;

void createFile(const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        cout << "Error opening " << filename << endl;
        return;
    }

    const char* lines[10] = {
        "cat dog bird\n",
        "apple banana apple\n",
        "one two three four\n",
        "sun moon star sun\n",
        "hello world\n",
        "red green blue red\n",
        "cpp is simple\n",
        "code test debug test\n",
        "just a normal line\n",
        "win lose win\n"
    };

    for (int i = 0; i < 10; i++) {
        fputs(lines[i], f);
    }

    fclose(f);
}

void printFile(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        cout << "Error opening " << filename << endl;
        return;
    }

    char buf[MAXLINE];
    while (fgets(buf, MAXLINE, f) != NULL) {
        cout << buf;
    }

    fclose(f);
}

bool hasDuplicateWords(const char* line) {
    char temp[MAXLINE];
    strcpy(temp, line);

    char* words[100];
    int count = 0;

    char* token = strtok(temp, " \t\n\r.,!?;:");
    while (token != NULL && count < 100) {
        words[count++] = token;
        token = strtok(NULL, " \t\n\r.,!?;:");
    }

    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                return true;
            }
        }
    }

    return false;
}

void copyLines(const char* src, const char* dst) {
    FILE* in = fopen(src, "r");
    FILE* out = fopen(dst, "w");
    if (!in || !out) {
        cout << "Error opening files" << endl;
        if (in) fclose(in);
        if (out) fclose(out);
        return;
    }

    char buf[MAXLINE];
    while (fgets(buf, MAXLINE, in) != NULL) {
        if (hasDuplicateWords(buf)) {
            fputs(buf, out);
        }
    }

    fclose(in);
    fclose(out);
}

int countVowelsInLastLine(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        cout << "Error opening " << filename << endl;
        return -1;
    }

    char buf[MAXLINE];
    char lastLine[MAXLINE] = "";
    bool hasLines = false;

    while (fgets(buf, MAXLINE, f) != NULL) {
        strcpy(lastLine, buf);
        hasLines = true;
    }

    fclose(f);

    if (!hasLines) {
        return 0;
    }

    const char* vowels = "aeiouy";
    int count = 0;

    for (int i = 0; lastLine[i] != '\0'; i++) {
        char c = tolower((unsigned char)lastLine[i]);
        if (strchr(vowels, c) != NULL) {
            count++;
        }
    }

    return count;
}

int main() {
    const char* f1 = "F1.txt";
    const char* f2 = "F2.txt";

    createFile(f1);

    cout << "F1.txt:" << endl;
    printFile(f1);

    copyLines(f1, f2);

    cout << "\nF2.txt:" << endl;
    printFile(f2);

    int vowels = countVowelsInLastLine(f2);
    cout << "\nVowels in the last line of F2: " << vowels << endl;

    return 0;
}
