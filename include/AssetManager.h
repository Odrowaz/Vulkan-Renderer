#pragma once

#include "Common.h"
#include <string>
#include <unordered_map>

template <typename T> class AssetManager {
  private:
	std::string Name;

  protected:
	std::unordered_map<std::string, T> Cache;
	virtual T InnerLoad(const std::string &InPath) = 0;
	virtual void InnerUnload(T Asset) = 0;

  public:
	explicit AssetManager(std::string InName) : Name(std::move(InName)) {}
	virtual ~AssetManager() {
		if (!Cache.empty()) {
			LOG_WARN("[AssetManager] {} Cache not empty! Data will leak", Name);
		}
	}
	T Load(const std::string &InPath);
	void UnloadAll();
};

template <typename T> T AssetManager<T>::Load(const std::string &InPath) {
	if (const auto &It = Cache.find(InPath); It != Cache.end()) {
		LOG_DEBUG("[AssetManager] Returning already loaded {} \"{}\"", Name, InPath);

		return It->second;
	}

	auto handle = InnerLoad(InPath);
	Cache.emplace(InPath, handle);
	return handle;
}

template <typename T> void AssetManager<T>::UnloadAll() {
	for (const auto &Entry : Cache) {
		InnerUnload(Entry.second);
	}
	Cache.clear();
}