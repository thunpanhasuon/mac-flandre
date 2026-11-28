#include "AssetManager.h"

#include <fstream>
#include <iostream>

void AssetManager::hello() {
  std::cout << "hello\n";
}

AssetManager::AssetManager(const std::string &path) {
  std::ifstream file(path);
  file >> assets;
}

std::vector<Texture2D> AssetManager::LoadAnimation(const std::string &animation) const {
  const auto frames = assets.find(animation);
  if (frames == assets.end()) {
    return {};
  }

  std::vector<Texture2D> textures;
  textures.reserve(frames->size());

  for (const auto &frame : *frames) {
    const auto &texturePath = frame.get_ref<const std::string &>();
    Texture2D texture = LoadTexture(texturePath.c_str());
    SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    textures.push_back(texture);
  }

  return textures;
}
