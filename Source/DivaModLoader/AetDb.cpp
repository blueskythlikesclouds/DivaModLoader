#include "Types.h"
#include "AetDb.h"

struct AetSetEntry
{
	struct AetSetInfo
	{
		uint32_t id;
		const char* name;
		INSERT_PADDING(0x20);
	};

	INSERT_PADDING(0x8);
	AetSetInfo info;
};

struct AetSetComparer
{
	bool operator()(const AetSetEntry& entry, uint32_t id) const { return entry.info.id < id; }
	bool operator()(uint32_t id, const AetSetEntry& entry) const { return id < entry.info.id; }
};

static prj::vector<AetSetEntry>* aetSetEntries = reinterpret_cast<prj::vector<AetSetEntry>*>(0x1414AB488);
static AetSetEntry::AetSetInfo* defaultAetSetEntry = reinterpret_cast<AetSetEntry::AetSetInfo*>(0x140DAEC60);

// See `AetDbImp.asm` for implementation.
HOOK(AetSetEntry::AetSetInfo*, __fastcall, GetAetSetEntry, 0x1518B3D40, void* a1, uint32_t id);

AetSetEntry::AetSetInfo* getAetSetEntryImp(void* a1, uint32_t id)
{
	// Execute a binary search for the AetSetInfo. This vector is already sorted by the game so
	// we don't need to worry about that. Also make sure the returned AetSet id matches because
	// when the entry is missing, std::equal_range will return the nearest entry and we don't
	// want that!
	auto it = std::equal_range(aetSetEntries->begin(), aetSetEntries->end(), id, AetSetComparer()).first;
	if (it == aetSetEntries->end() || it->info.id != id)
		return defaultAetSetEntry;

	return &it->info;
}

void AetDB::init()
{
	// NOP-out the code that creates the lookup array for AetSetInfo
	WRITE_NOP(0x14029363F, 0x69);
	INSTALL_HOOK(GetAetSetEntry);
}