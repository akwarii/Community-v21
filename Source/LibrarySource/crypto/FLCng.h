#ifndef __FLCNG_H__
#define __FLCNG_H__

// Windows CNG (bcrypt) helpers of the crypto library; include only in its
// .cpp files.

#include "FLCryptoCommon.h"

#include <bcrypt.h>

#pragma comment(lib, "bcrypt.lib")

// An algorithm provider, opened once and kept for the life of the program.
// szChainingMode: BCRYPT_CHAIN_MODE_ECB / _CBC for a block cipher, nullptr for
// a hash. Returns nullptr when the provider cannot be opened.
BCRYPT_ALG_HANDLE FLCngProvider(LPCWSTR szAlgorithm, LPCWSTR szChainingMode);

// A symmetric key on that provider, nullptr on failure.
BCRYPT_KEY_HANDLE FLCngKey(BCRYPT_ALG_HANDLE hAlg, const UCHAR *pbKey,
                           ULONG cbKey);

#endif
