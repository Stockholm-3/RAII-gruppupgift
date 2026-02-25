#include <iostream>
#include <cstdio>

class SimpleFile{
    private:
        std::FILE* file;
        const char* filename;
    public:
        SimpleFile(const char* filename, const char* mode){
            std::cout << "Opening FILE: " << filename << "\r\n";
            this->file = fopen(filename, mode);

            if(!file){
                std::cerr << "Failed to open file: " << filename << "\r\n";
            }

        }
        ~SimpleFile(){
            std::cout << "Closing file: " << filename << "\r\n";
            fclose(file);
        }

        void write(const char* text){
            fprintf(file,"%s", text);
        }
};

int main(){
    {
    SimpleFile out("example.txt", "w");    
    out.write("Hello world!\r\n");
    out.write("How are you doing?\r\n");
    out.write("Scoobert\r\n");
    out.write("Bingus schmungus\n -- sun tzu\n");
    out.write("I'm gay and no one will know...\n");
    out.write("i think the guy above me is too quirky for his own good\n");
    }
    
    if (std::FILE* f =fopen("example.txt", "r")){
        char buf[256];
        while(fgets(buf ,sizeof(buf),f)){
            std::cout << buf;
        } 
        fclose(f);
    }
}