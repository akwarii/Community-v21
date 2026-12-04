#include "FLCng.h"

#include <map>
#include <mutex>
#include <string>

namespace {
// The providers stay open until the process ends (never closed): a key of a
// global object may be destroyed at exit after any static would be.
struct Providers {
  std::mutex kLock;
  std::map<std::wstring, BCRYPT_ALG_HANDLE> mapOpen;
};

Providers &GetProviders() {
  static Providers *pProviders = new Providers;
  return *pProviders;
}
} // namespace

BCRYPT_ALG_HANDLE FLCngProvider(LPCWSTR szAlgorithm, LPCWSTR szChainingMode) {
  Providers &kProviders = GetProviders();
  const std::wstring strKey = std::wstring(szAlgorithm) + L"/" +
                              (szChainingMode != nullptr ? szChainingMode : L"");
  std::lock_guard<std::mutex> kGuard(kProviders.kLock);
  auto it = kProviders.mapOpen.find(strKey);
  if (it != kProviders.mapOpen.end())
    return it->second;

  BCRYPT_ALG_HANDLE hAlg = nullptr;
  if (!BCRYPT_SUCCESS(
          ::BCryptOpenAlgorithmProvider(&hAlg, szAlgorithm, nullptr, 0)))
    return nullptr;
  if (szChainingMode != nullptr) {
    const ULONG cb =
        static_cast<ULONG>((::wcslen(szChainingMode) + 1) * sizeof(WCHAR));
    if (!BCRYPT_SUCCESS(::BCryptSetProperty(
            hAlg, BCRYPT_CHAINING_MODE,
            reinterpret_cast<PUCHAR>(const_cast<LPWSTR>(szChainingMode)), cb,
            0))) {
      ::BCryptCloseAlgorithmProvider(hAlg, 0);
      return nullptr;
    }
  }
  kProviders.mapOpen.emplace(strKey, hAlg);
  return hAlg;
}

BCRYPT_KEY_HANDLE FLCngKey(BCRYPT_ALG_HANDLE hAlg, const UCHAR *pbKey,
                           ULONG cbKey) {
  if (hAlg == nullptr)
    return nullptr;
  BCRYPT_KEY_HANDLE hKey = nullptr;
  if (!BCRYPT_SUCCESS(::BCryptGenerateSymmetricKey(
          hAlg, &hKey, nullptr, 0, const_cast<PUCHAR>(pbKey), cbKey, 0)))
    return nullptr;
  return hKey;
}
