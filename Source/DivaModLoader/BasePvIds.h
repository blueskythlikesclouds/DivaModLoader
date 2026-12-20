#pragma once

extern const bool BASE_PV_IDS[1000];

inline bool isBasePvId(int32_t pvId)
{
	return (pvId >= 0) && (pvId < std::size(BASE_PV_IDS)) && BASE_PV_IDS[pvId];
}