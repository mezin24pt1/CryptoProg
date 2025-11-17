#include <iostream>
#include <fstream>
#include <string>
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/filters.h>
#include <cryptopp/pwdbased.h>
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>
#include <cryptopp/osrng.h>
#include <cryptopp/files.h>  

using namespace std;
using namespace CryptoPP;


void print_usage() {
    cout << "Программа шифрования/дешифрования файлов" << endl;
    cout << "Использование:" << endl;
    cout << "  Шифрование:  cipher_app -e <input_file> <output_file> <password>" << endl;
    cout << "  Дешифрование: cipher_app -d <input_file> <output_file> <password>" << endl;
    cout << endl;
    cout << "Примеры:" << endl;
    cout << "  cipher_app -e secret.txt encrypted.enc \"mypassword\"" << endl;
    cout << "  cipher_app -d encrypted.enc decrypted.txt \"mypassword\"" << endl;
    cout << endl;
    cout << "Алгоритм: AES-256 в режиме CBC" << endl;
}


void derive_key(const string& password, byte* key, byte* iv) {
    byte salt[] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    
 
    PKCS5_PBKDF2_HMAC<SHA256> pbkdf;
    pbkdf.DeriveKey(key, AES::DEFAULT_KEYLENGTH, 0, 
                   (byte*)password.data(), password.size(),
                   salt, sizeof(salt), 1000);
    
  
    PKCS5_PBKDF2_HMAC<SHA1> pbkdf_iv;
    pbkdf_iv.DeriveKey(iv, AES::BLOCKSIZE, 0,
                      (byte*)password.data(), password.size(),
                      salt, sizeof(salt), 1000);
}


bool encrypt_file(const string& input_file, const string& output_file, const string& password) {
    try {
       
        byte key[AES::DEFAULT_KEYLENGTH];
        byte iv[AES::BLOCKSIZE];
        derive_key(password, key, iv);
        
    
        CBC_Mode<AES>::Encryption encryption;
        encryption.SetKeyWithIV(key, sizeof(key), iv, sizeof(iv));
        
   
        FileSource fs(input_file.c_str(), true,
                     new StreamTransformationFilter(encryption,
                     new FileSink(output_file.c_str())));
        
        cout << "Файл успешно зашифрован: " << output_file << endl;
        return true;
        
    } catch (const Exception& e) {
        cerr << "Ошибка шифрования: " << e.what() << endl;
        return false;
    }
}


bool decrypt_file(const string& input_file, const string& output_file, const string& password) {
    try {
   
        byte key[AES::DEFAULT_KEYLENGTH];
        byte iv[AES::BLOCKSIZE];
        derive_key(password, key, iv);
        

        CBC_Mode<AES>::Decryption decryption;
        decryption.SetKeyWithIV(key, sizeof(key), iv, sizeof(iv));
        

        FileSource fs(input_file.c_str(), true,
                     new StreamTransformationFilter(decryption,
                     new FileSink(output_file.c_str())));
        
        cout << "Файл успешно расшифрован: " << output_file << endl;
        return true;
        
    } catch (const Exception& e) {
        cerr << "Ошибка дешифрования: " << e.what() << endl;
        return false;
    }
}

int main(int argc, char* argv[]) {
  
    if (argc == 1 || (argc != 5 && argc != 2)) {
        print_usage();
        return 1;
    }
    
    string mode = argv[1];
    

    if (mode == "-h" || mode == "--help") {
        print_usage();
        return 0;
    }
    
    if (argc != 5) {
        print_usage();
        return 1;
    }
    
    string input_file = argv[2];
    string output_file = argv[3];
    string password = argv[4];
    
    if (mode == "-e") {
     
        if (!encrypt_file(input_file, output_file, password)) {
            return 1;
        }
    } else if (mode == "-d") {

        if (!decrypt_file(input_file, output_file, password)) {
            return 1;
        }
    } else {
        cerr << "Неверный режим работы. Используйте -e для шифрования или -d для дешифрования." << endl;
        print_usage();
        return 1;
    }
    
    return 0;
}
