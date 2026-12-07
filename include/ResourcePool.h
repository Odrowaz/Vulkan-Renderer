#pragma once

#include "Common.h"
#include <cstdint>
#include <functional>
#include <vector>

template <typename T> struct Handle {
	uint32_t Index = UINT32_MAX;
	uint32_t Generation = 0;
	uint64_t Key() const { return (uint64_t(Index) << 32) | Generation; }
};

template <typename T> struct Slot {
	T Item;
	uint32_t Generation = 0;
	bool Alive = false;
};

template <typename T> class ResourcePool {
  private:
	std::string DebugName;
	std::vector<Slot<T>> Slots;
	std::vector<uint32_t> FreeSlots;

  public:
	explicit ResourcePool(std::string InDebugName) : DebugName(std::move(InDebugName)) {}
	Handle<T> Create(T &&Resource);
	bool IsValid(Handle<T> H) const;
	T *Get(Handle<T> H) const;
	bool Destroy(Handle<T> H);
	void ForEachAlive(std::function<void(T &)> CB);
};

template <typename T> Handle<T> ResourcePool<T>::Create(T &&Resource) {
	uint32_t index = Slots.size();
	if (FreeSlots.empty()) {
		Slots.push_back({std::move(Resource), 0, true});
	} else {
		index = FreeSlots.back();
		FreeSlots.pop_back();
		Slots[index].Item = std::move(Resource);
		Slots[index].Alive = true;
	}

	return {index, Slots[index].Generation};
}

template <typename T> T *ResourcePool<T>::Get(Handle<T> H) const {
	if (IsValid(H)) {
		return &Slots[H.Index].Item;
	}
	return nullptr;
}

template <typename T> bool ResourcePool<T>::Destroy(Handle<T> H) {
	if (IsValid(H)) {
		Slots[H.Index].Alive = false;
		++Slots[H.Index].Generation;
		FreeSlots.push_back(H.Index);
		return true;
	}
	return false;
}

template <typename T> void ResourcePool<T>::ForEachAlive(std::function<void(T &)> CB) {
	for (Slot<T> &slot : Slots) {
		if (slot.Alive) {
			CB(slot.Item);
		}
	}
}

template <typename T> bool ResourcePool<T>::IsValid(Handle<T> H) const {
	if (Slots.size() > H.Index && Slots[H.Index].Generation == H.Generation && Slots[H.Index].Alive) {
		return true;
	}
	return false;
}