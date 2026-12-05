#include "FLMD5.h"

#include "FLCng.h"
#include <cstring>


// MD5 as 32 lower-case hex digits, by Windows CNG (bcrypt); out is empty when
// the hash fails or out is too small.
void md5(char *out, size_t cchQut, const BYTE *pbContent, DWORD cbContent) {
  if (out == nullptr || cchQut == 0)
    return;
  out[0] = '\0';
  if (cchQut < 33)
    return;

  const BCRYPT_ALG_HANDLE hAlg = FLCngProvider(BCRYPT_MD5_ALGORITHM, nullptr);
  BCRYPT_HASH_HANDLE hHash = nullptr;
  if (hAlg == nullptr ||
      !BCRYPT_SUCCESS(
          ::BCryptCreateHash(hAlg, &hHash, nullptr, 0, nullptr, 0, 0)))
    return;
  UCHAR hash[16];
  const bool bOk =
      BCRYPT_SUCCESS(::BCryptHashData(hHash, const_cast<PUCHAR>(pbContent),
                                      cbContent, 0)) &&
      BCRYPT_SUCCESS(::BCryptFinishHash(hHash, hash, sizeof(hash), 0));
  ::BCryptDestroyHash(hHash);
  if (!bOk)
    return;

  static const char kHex[] = "0123456789abcdef";
  for (int i = 0; i < 16; ++i) {
    out[i * 2] = kHex[hash[i] >> 4];
    out[i * 2 + 1] = kHex[hash[i] & 0x0f];
  }
  out[32] = '\0';
}

void md5(char *out, size_t cchQut, const char *in) {
  md5(out, cchQut, reinterpret_cast<const BYTE *>(in),
      static_cast<DWORD>(std::strlen(in)));
}
