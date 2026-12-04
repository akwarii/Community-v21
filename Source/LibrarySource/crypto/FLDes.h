#ifndef __FLDES_H__
#define __FLDES_H__

#include "FLCryptoCommon.h"

// Triple DES (three keys, encrypt-decrypt-encrypt) on single 8-byte blocks
// (ECB), done by Windows CNG (bcrypt). Used for the encrypted config files
// (CommonDefine/FLFileEncryption) and the encrypted database passwords
// (Database/Query.cpp); the bytes are those of the old hand-written DES.

#ifndef uint8
#define uint8 unsigned char
#endif

#ifndef uint32
#define uint32 unsigned long int
#endif

class FL_des3_context {
public:
  FL_des3_context() = default;
  ~FL_des3_context();

  FL_des3_context(const FL_des3_context &) = delete;
  FL_des3_context &operator=(const FL_des3_context &) = delete;

  void *hKey = nullptr; // BCRYPT_KEY_HANDLE
};

int des3_set_3keys(FL_des3_context *ctx, uint8 key1[8], uint8 key2[8],
                   uint8 key3[8]);
void des3_encrypt(FL_des3_context *ctx, uint8 input[8], uint8 output[8]);
void des3_decrypt(FL_des3_context *ctx, uint8 input[8], uint8 output[8]);

#endif // __FLDES_H__
