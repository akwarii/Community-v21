#ifndef __FLRIJNDAEL_H__
#define __FLRIJNDAEL_H__

#include "FLCryptoCommon.h"

#include <cstddef>

// AES-128 (Rijndael with 16-byte blocks) with the fixed game key, done by
// Windows CNG (bcrypt). The client encrypts the login password with it in CBC
// mode (Neuz/DPCertified.cpp) and the certifier decrypts it
// (Certifier/DPCertifier.cpp); the chain starts at zero after ResetChain() and
// continues across calls, like the old hand-written Rijndael.
class CRijndael {
public:
  static CRijndael *GetInstance();

  enum { ECB = 0, CBC = 1 };

  CRijndael();
  ~CRijndael();

  CRijndael(const CRijndael &) = delete;
  CRijndael &operator=(const CRijndael &) = delete;

  void ResetChain();
  // n must be a multiple of 16 (std::exception otherwise)
  void Encrypt(char const *in, char *result, size_t n, int iMode = ECB);
  void Decrypt(char const *in, char *result, size_t n, int iMode = ECB);

private:
  enum { BLOCK_SIZE = 16 };

  void Run(char const *in, char *result, size_t n, int iMode, bool bEncrypt);

  void *m_hEcb; // BCRYPT_KEY_HANDLE
  void *m_hCbc; // BCRYPT_KEY_HANDLE
  unsigned char m_chain[BLOCK_SIZE];
};

#define g_xRijndael CRijndael::GetInstance()

#endif // __FLRIJNDAEL_H__
