#include "StdAfx.h"

#include "FLAngelSummon.h"
#include "../Common/FLToml.h"

FLAngelSummon &FLAngelSummon::GetInstance() {
  static FLAngelSummon kInstance;
  return kInstance;
}

bool FLAngelSummon::Load(const char *szFile) {
  FLToml kToml;
  if (!kToml.Load(szFile))
    return false;

  bool bOk = kToml.Need("materials");
  std::set<unsigned int> setMaterials;
  for (int nItem : kToml.Symbols("materials", "II_"))
    setMaterials.insert(static_cast<unsigned int>(nItem));

  std::vector<Entry> vecResults;
  for (const FLTomlTable &kResult : kToml.Tables("result")) {
    Entry kEntry;
    bOk &= kResult.Need("item");
    kEntry.item = static_cast<unsigned int>(kResult.Symbol("item", 0, "II_"));
    if (vecResults.empty()) {
      if (kResult.Has("percent_per_material")) {
        FLERROR_LOG(PROGRAM_NAME,
                    _T("[ TOML %s line %d result.percent_per_material: the ")
                    _T("first result gets the rest of 100 ]"),
                    szFile, kResult.Line("percent_per_material"));
        bOk = false;
      }
    } else {
      bOk &= kResult.Need("percent_per_material");
      kEntry.percentPerMaterial = kResult.Float("percent_per_material");
    }
    vecResults.push_back(kEntry);
  }
  if (vecResults.empty()) {
    FLERROR_LOG(PROGRAM_NAME, _T("[ TOML %s: no [[result]] ]"), szFile);
    bOk = false;
  }
  kToml.ReportUnused();
  if (!bOk || !kToml.Ok())
    return false;

  m_setMaterials.swap(setMaterials);
  m_vecResults.swap(vecResults);
  return true;
}

std::vector<float> FLAngelSummon::CumulativeRates(int nMaterials) const {
  const float fMaterials = static_cast<float>(nMaterials);
  std::vector<float> vecRates(m_vecResults.size(), 0.0f);
  if (vecRates.empty())
    return vecRates;
  // the rest for the first result: summed from the last result to the second,
  // the order of the old hard-coded maths
  float fOthers = 0.0f;
  for (size_t i = m_vecResults.size() - 1; i >= 1; --i)
    fOthers += fMaterials * m_vecResults[i].percentPerMaterial;
  float fSum = 100.0f - fOthers;
  vecRates[0] = fSum;
  for (size_t i = 1; i < m_vecResults.size(); ++i) {
    fSum += fMaterials * m_vecResults[i].percentPerMaterial;
    vecRates[i] = fSum;
  }
  return vecRates;
}

unsigned int FLAngelSummon::Result(int nMaterials, float fRoll) const {
  const std::vector<float> vecRates = CumulativeRates(nMaterials);
  for (size_t i = 0; i < vecRates.size(); ++i)
    if (fRoll <= vecRates[i])
      return m_vecResults[i].item;
  return 0;
}
