#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip> 
#include <sodium.h>

bool derive_key(const std::string& password, const std::vector<unsigned char>& salt, std::vector<unsigned char>& key) {
    return crypto_pwhash(key.data(), key.size(), password.c_str(), password.length(),
                         salt.data(), crypto_pwhash_OPSLIMIT_INTERACTIVE,
                         crypto_pwhash_MEMLIMIT_INTERACTIVE, crypto_pwhash_ALG_DEFAULT) == 0;
}

int main() {
    if (sodium_init() < 0) {
        std::cerr << "Libsodium Init Fehler!" << std::endl;
        return 1;
    }
    // === phase 1 encrypt ===
    std::string password = "SecretPassword123!";
    std::string filename = "vault.bin";

    // text to encrypt
    std::string plaintext = "This is a very secret secret!";
    
    // generate key
    std::vector<unsigned char> salt(crypto_pwhash_SALTBYTES);
    randombytes_buf(salt.data(), salt.size());
    std::vector<unsigned char> key(crypto_secretbox_KEYBYTES);
    if (!derive_key(password, salt, key)) return 1;

    // generate NEW nonce
    std::vector<unsigned char> nonce(crypto_secretbox_NONCEBYTES);
    randombytes_buf(nonce.data(), nonce.size());

    // request memory
    std::vector<unsigned char> ciphertext(plaintext.length() + crypto_secretbox_MACBYTES);

    // encrypt with secretbox
    crypto_secretbox_easy(ciphertext.data(), 
                          reinterpret_cast<const unsigned char*>(plaintext.data()), 
                          plaintext.length(), 
                          nonce.data(), 
                          key.data());

    std::cout << "Ciphertext in Hex:\n> ";
    for (unsigned char byte : ciphertext) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte);
    }
    std::cout << std::dec << "\n\n";

    // create output file: salt, nonce & ciphertext
    std::ofstream outfile(filename, std::ios::binary);
    outfile.write(reinterpret_cast<const char*>(salt.data()), salt.size());
    outfile.write(reinterpret_cast<const char*>(nonce.data()), nonce.size());
    outfile.write(reinterpret_cast<const char*>(ciphertext.data()), ciphertext.size());
    outfile.close();

    std::cout << "File '" << filename << "' was created!\n\n";

    // === phase 2 decrypt ===
    // open file
    std::ifstream infile(filename, std::ios::binary | std::ios::ate);
    if (!infile.is_open()) {
        std::cerr << "Error File not found!" << std::endl;
        return 1;
    }
    std::streamsize fileSize = infile.tellg();
    infile.seekg(0, std::ios::beg);

    // check file size
    size_t headerSize = crypto_pwhash_SALTBYTES + crypto_secretbox_NONCEBYTES;
    if (fileSize < headerSize + crypto_secretbox_MACBYTES) {
        std::cerr << "File is corrupted or invalid!" << std::endl;
        return 1;
    }

    // read salt and nonce from header
    std::vector<unsigned char> read_salt(crypto_pwhash_SALTBYTES);
    std::vector<unsigned char> read_nonce(crypto_secretbox_NONCEBYTES);
    infile.read(reinterpret_cast<char*>(read_salt.data()), read_salt.size());
    infile.read(reinterpret_cast<char*>(read_nonce.data()), read_nonce.size());

    // read ciphertext
    size_t cipherSize = fileSize - headerSize;
    std::vector<unsigned char> read_ciphertext(cipherSize);
    infile.read(reinterpret_cast<char*>(read_ciphertext.data()), read_ciphertext.size());
    infile.close();

    // reconstruct key
    std::vector<unsigned char> reconstructed_key(crypto_secretbox_KEYBYTES);
    if (!derive_key(password, read_salt, reconstructed_key)) return 1;

  
    // decrypt, plaintext is macbytes shorter than ciphertext
    std::vector<unsigned char> decrypted_text(cipherSize - crypto_secretbox_MACBYTES);
    
    if (crypto_secretbox_open_easy(decrypted_text.data(), 
                                   read_ciphertext.data(), 
                                   read_ciphertext.size(), 
                                   read_nonce.data(), 
                                   reconstructed_key.data()) != 0) {
        std::cerr << "Decryption Failed!" << std::endl;
        return 1;
    }

    // output
    std::string final_text(decrypted_text.begin(), decrypted_text.end());
    std::cout << "Success! Decrypted Text:\n> " << final_text << std::endl;

    return 0;
}