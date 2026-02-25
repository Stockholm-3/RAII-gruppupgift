#include <cstdio>
#include <iostream>
#include <stdexcept>

class SimpleFile {
  private:
    std::FILE *file;
    const char *filename;

  public:
    SimpleFile(const char *filename, const char *mode) {
        std::cout << "Opening FILE: " << filename << "\r\n";
        this->file = fopen(filename, mode);

        if (!file) {
            std::cerr << "Failed to open file: " << filename << "\r\n";
        }
    }
    ~SimpleFile() {
        std::cout << "Closing file: " << filename << "\r\n";
        fclose(file);
    }

    void write(const char *text) { fprintf(file, "%s", text); }

    int getc() { return fgetc(file); }
    
    void putc(int ch) { fputc(ch, file); }

    bool eof() const { return feof(file); }
};

void copyFile(const char *srcName, const char *dstName,
              bool simulateError = false) {
    SimpleFile src(srcName, "r");
    SimpleFile dst(dstName, "w");

    int ch;
    int counter = 0;
    while ((ch = src.getc()) != EOF) {
        dst.putc(ch);

        counter++;
        if (simulateError && counter == 10) {
            throw std::runtime_error("Simulerat fel mitt i kopiering!");
        }
    }

    std::cout << "Kopiering klar\n";
}

int main() {
    const char *sourceFile = "source.txt";
    const char *destFile = "dest.txt";

    {
        SimpleFile out(sourceFile, "w");
        out.write("Detta är en testfil med flera rader.\nRad 2\nRad 3\n");
    }

    try {
        copyFile(sourceFile, destFile, true); // simulera fel
    } catch (const std::exception &e) {
        std::cerr << "Fel inträffade: " << e.what() << "\n";
    }

    std::cout << "Programmet fortsätter, alla filer stängdes korrekt.\n";

    return 0;
}