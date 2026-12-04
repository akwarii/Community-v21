#include "FLDes.h"

#include "FLCng.h"
#include <cstring>


FL_des3_context::~FL_des3_context() {
  if (hKey != nullptr)
    ::BCryptDestroyKey(static_cast<BCRYPT_KEY_HANDLE>(hKey));
}

int des3_set_3keys(FL_des3_context *ctx, uint8 key1[8], uint8 key2[8],
                   uint8 key3[8]) {
  if (ctx->hKey != nullptr) {
    ::BCryptDestroyKey(static_cast<BCRYPT_KEY_HANDLE>(ctx->hKey));
    ctx->hKey = nullptr;
  }

  UCHAR key[24];
  std::memcpy(key, key1, 8);
  std::memcpy(key + 8, key2, 8);
  std::memcpy(key + 16, key3, 8);

  BCRYPT_KEY_HANDLE hKey = FLCngKey(
      FLCngProvider(BCRYPT_3DES_ALGORITHM, BCRYPT_CHAIN_MODE_ECB), key,
      sizeof(key));
  SecureZeroMemory(key, sizeof(key));
  if (hKey == nullptr)
    return 1;
  ctx->hKey = hKey;
  return 0;
}

static void Des3Block(FL_des3_context *ctx, uint8 input[8], uint8 output[8],
                      bool bEncrypt) {
  if (ctx->hKey == nullptr) {
    std::memset(output, 0, 8);
    return;
  }
  ULONG cbResult = 0;
  const BCRYPT_KEY_HANDLE hKey = static_cast<BCRYPT_KEY_HANDLE>(ctx->hKey);
  if (bEncrypt)
    ::BCryptEncrypt(hKey, input, 8, nullptr, nullptr, 0, output, 8, &cbResult,
                    0);
  else
    ::BCryptDecrypt(hKey, input, 8, nullptr, nullptr, 0, output, 8, &cbResult,
                    0);
}

void des3_encrypt(FL_des3_context *ctx, uint8 input[8], uint8 output[8]) {
  Des3Block(ctx, input, output, true);
}

void des3_decrypt(FL_des3_context *ctx, uint8 input[8], uint8 output[8]) {
  Des3Block(ctx, input, output, false);
}
