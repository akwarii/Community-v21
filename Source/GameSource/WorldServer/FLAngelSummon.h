#pragma once

#include <set>
#include <vector>

// The angel creation (CDPSrvr::OnCreateAngel): Item/AngelSummon.toml. The
// player gives up to two stacks of items; n is the number of given items that
// are materials. The results are tried in file order against a roll of
// 0.0 ... 99.9: every result after the first has n * percent_per_material
// percent, the first one the rest of 100.
class FLAngelSummon {
public:
  static FLAngelSummon &GetInstance();

  // (Re)reads the file; logs and keeps the previous data on failure.
  bool Load(const char *szFile = "Item/AngelSummon.toml");

  bool IsMaterial(unsigned int dwItemId) const {
    return m_setMaterials.count(dwItemId) != 0;
  }
  // The cumulative percent of each result for nMaterials materials, in file
  // order (same float maths as the old hard-coded rates).
  std::vector<float> CumulativeRates(int nMaterials) const;
  // The result item for the roll fRoll (0.0 ... 99.9), 0 when none.
  unsigned int Result(int nMaterials, float fRoll) const;

private:
  struct Entry {
    unsigned int item = 0;
    float percentPerMaterial = 0.0f; // not used by the first result
  };
  std::set<unsigned int> m_setMaterials;
  std::vector<Entry> m_vecResults;
};
