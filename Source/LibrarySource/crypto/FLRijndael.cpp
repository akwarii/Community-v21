#include "FLRijndael.h"

#include "FLCng.h"
#include <cstring>
#include <exception>


namespace {
// the key of the old code: "dldhsvmflvm" padded with zeros to 16 bytes
const UCHAR kGameKey[16] = {'d', 'l', 'd', 'h', 's', 'v', 'm', 'f',
                            'l', 'v', 'm', 0,   0,   0,   0,   0};

void *MakeKey(LPCWSTR szChainingMode) {
  return FLCngKey(FLCngProvider(BCRYPT_AES_ALGORITHM, szChainingMode),
                  kGameKey, sizeof(kGameKey));
}
} // namespace

CRijndael *CRijndael::GetInstance() {
  static CRijndael xRijndael;
  return &xRijndael;
}

CRijndael::CRijndael()
    : m_hEcb(MakeKey(BCRYPT_CHAIN_MODE_ECB)),
      m_hCbc(MakeKey(BCRYPT_CHAIN_MODE_CBC)) {
  ResetChain();
}

CRijndael::~CRijndael() {
  if (m_hEcb != nullptr)
    ::BCryptDestroyKey(static_cast<BCRYPT_KEY_HANDLE>(m_hEcb));
  if (m_hCbc != nullptr)
    ::BCryptDestroyKey(static_cast<BCRYPT_KEY_HANDLE>(m_hCbc));
}

void CRijndael::ResetChain() { std::memset(m_chain, 0, sizeof(m_chain)); }

void CRijndael::Encrypt(char const *in, char *result, size_t n, int iMode) {
  Run(in, result, n, iMode, true);
}

void CRijndael::Decrypt(char const *in, char *result, size_t n, int iMode) {
  Run(in, result, n, iMode, false);
}

void CRijndael::Run(char const *in, char *result, size_t n, int iMode,
                    bool bEncrypt) {
  if (n == 0 || n % BLOCK_SIZE != 0)
    throw std::exception("Data length not multiple of Block Size");
  void *hKey = iMode == CBC ? m_hCbc : m_hEcb;
  if (hKey == nullptr)
    throw std::exception("Object not Initialized");

  // CBC: bcrypt reads the chain from m_chain and leaves the last cipher block
  // in it, so the next call continues the chain
  PUCHAR pbIV = iMode == CBC ? m_chain : nullptr;
  const ULONG cbIV = iMode == CBC ? BLOCK_SIZE : 0;
  ULONG cbResult = 0;
  const ULONG cb = static_cast<ULONG>(n);
  PUCHAR pbIn = reinterpret_cast<PUCHAR>(const_cast<char *>(in));
  PUCHAR pbOut = reinterpret_cast<PUCHAR>(result);
  const BCRYPT_KEY_HANDLE h = static_cast<BCRYPT_KEY_HANDLE>(hKey);
  const NTSTATUS status =
      bEncrypt ? ::BCryptEncrypt(h, pbIn, cb, nullptr, pbIV, cbIV, pbOut, cb,
                                 &cbResult, 0)
               : ::BCryptDecrypt(h, pbIn, cb, nullptr, pbIV, cbIV, pbOut, cb,
                                 &cbResult, 0);
  if (!BCRYPT_SUCCESS(status))
    throw std::exception("AES failed");
}
