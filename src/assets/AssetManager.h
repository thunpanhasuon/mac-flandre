#pragma once

#include <nlohmann/json.hpp>
#include <raylib.h>
#include <string>
#include <vector>

class AssetManager {
public:
  void hello();

  explicit AssetManager(const std::string &path);

  // Requires an open Raylib window. The caller owns and unloads the textures.
  std::vector<Texture2D> LoadAnimation(const std::string &animation) const;

private:
  nlohmann::json assets;
};
