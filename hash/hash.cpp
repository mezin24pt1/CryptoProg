#include <iostream>
#include <fstream>
#include <string>
#include <crypto++/cryptlib.h>
#include <crypto++/sha.h>
#include <crypto++/hex.h>
#include <crypto++/files.h>

using namespace std;
using namespace CryptoPP;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Использование: " << argv[0] << " <имя_файла>" << endl;
        return 1;
    }

    string filename = argv[1];
    
    try {
        // Создание хэш-объекта SHA-256
        SHA256 hash;
        string digest;
        
        // Чтение файла и вычисление хэша
        FileSource file(filename.c_str(), true, 
                       new HashFilter(hash,
                       new HexEncoder(
                       new StringSink(digest))));
        
        cout << "Файл: " << filename << endl;
        cout << "SHA-256 хэш: " << digest << endl;
        
    } catch (const Exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
