#include "assets/AssetManager.h"
#include "platform/MacPlatform.h"
#include "window/WindowDrag.h"
#include <algorithm>
#include <cstddef>
#include <vector>
#include <raylib.h>


class Flandre {
  
  private: 
  std::size_t idle_frame = 0;
  std::size_t look_left_frame = 0;
  std::size_t look_right_frame = 0;
  std::size_t reach_frame = 0;
  std::size_t wave_frame = 0;
  std::size_t hand_to_face_frame = 0;
  std::size_t down_frame = 0;

  std::vector<Texture2D> flan_sprites; 
  std::vector<Texture2D> flan_wings; 
  std::vector<Texture2D> left_look_sprites; 
  std::vector<Texture2D> right_look_sprites;
  std::vector<Texture2D> reach_sprites;
  std::vector<Texture2D> wave_sprites;
  std::vector<Texture2D> hand_to_face_sprites;
  std::vector<Texture2D> down_sprites;


  struct SpriteGroup {
    const char *animation;
    std::vector<Texture2D> Flandre::*textures;
  };

  static constexpr SpriteGroup sprite_groups[] = {
    {"idle", &Flandre::flan_sprites},
    {"wings", &Flandre::flan_wings},
    {"lookLeft", &Flandre::left_look_sprites},
    {"lookRight", &Flandre::right_look_sprites},
    {"reach", &Flandre::reach_sprites},
    {"wave", &Flandre::wave_sprites},
    {"handToFace", &Flandre::hand_to_face_sprites},
    {"down", &Flandre::down_sprites},
  };

  static void AdvanceFrame(float &timer, std::size_t &frame, std::size_t count) {
    if (timer >= 0.15f && count != 0) {
      timer = 0.0f;
      frame = (frame + 1) % count;
    }
  }

  std::size_t IdleFrameCount() const {
    return std::min(flan_sprites.size(), flan_wings.size());
  }

  void DrawFrame(const std::vector<Texture2D> &textures, std::size_t frame) const {
    if (frame < textures.size()) {
      DrawTextureEx(textures[frame], flan_position, 0.0f, scale, WHITE);
    }
  }

  public: 

    Vector2 flan_position = {0, 0};
    Vector2 flan_wings_offset = {1, 5}; 
    float scale = 3.0f;

    void LoadTextures() {
      const AssetManager assets{"asset/flandre.json"};
      for (const auto &[animation, textures] : sprite_groups) {
        this->*textures = assets.LoadAnimation(animation);
      }
    }

    void UnloadTextures() {
      for (const auto &group : sprite_groups) {
        auto &textures = this->*group.textures;
        for (const auto &texture : textures) {
          UnloadTexture(texture);
        }
        textures.clear();
      }
    }

    Vector2 flan_jealousy(int monitor_w, int monitor_h) {
      Vector2 user_mouse = GetMacOsGlobalMousePosition(); 
      float cen_x = monitor_w / 2.0f; 
      float cen_y = monitor_h / 2.0f; 
      float safe_zoon = 300.0f; 
      if (user_mouse.y > cen_y) {
        if (user_mouse.x < cen_x - safe_zoon) {
          return {1, 0};
        }
        if (user_mouse.x > cen_x + safe_zoon){
          return {0, 1};
        }
      } 

      return {0, 0};
    }
    
    void updateIdleFrames(float &timer) {
      AdvanceFrame(timer, idle_frame, IdleFrameCount());
    }

    void updateLookLeftFrames(float &timer) {
      AdvanceFrame(timer, look_left_frame, left_look_sprites.size());
    }

    void updateLookRightFrames(float &timer) {
      AdvanceFrame(timer, look_right_frame, right_look_sprites.size());
    }

    void updateReachFrames(float &timer) {
      AdvanceFrame(timer, reach_frame, reach_sprites.size());
    }

    void updateWaveFrames(float &timer) {
      AdvanceFrame(timer, wave_frame, wave_sprites.size());
    }

    void updateHandToFaceFrames(float &timer) {
      AdvanceFrame(timer, hand_to_face_frame, hand_to_face_sprites.size());
    }

    void updateDownFrames(float &timer) {
      AdvanceFrame(timer, down_frame, down_sprites.size());
    }

    void DrawFlandre() {
      if (idle_frame >= IdleFrameCount()) {
        return;
      }

      DrawTextureEx(flan_wings[idle_frame], 
          {flan_position.x + flan_wings_offset.x * scale, 
           flan_position.y + flan_wings_offset.y * scale
          }, 
          0.0f, 
          scale,
          WHITE
      );
      DrawTextureEx(flan_sprites[idle_frame], flan_position, 0.0f, scale, WHITE);
    }

    void DrawReach() {
      DrawFrame(reach_sprites, reach_frame);
    }

    void DrawWave() {
      DrawFrame(wave_sprites, wave_frame);
    }

    void DrawHandToFace() {
      DrawFrame(hand_to_face_sprites, hand_to_face_frame);
    }

    void DrawDown() {
      DrawFrame(down_sprites, down_frame);
    }

    void DrawLeft() {
      DrawFrame(left_look_sprites, look_left_frame);
    }

    void DrawRight() {
      DrawFrame(right_look_sprites, look_right_frame);
    }


};

int main() {
    constexpr int screenWidth = 400;
    constexpr int screenHeight = 300;

    SetConfigFlags(
        FLAG_WINDOW_UNDECORATED |
        FLAG_WINDOW_TRANSPARENT |
        FLAG_WINDOW_TOPMOST
    );

    InitWindow(screenWidth, screenHeight, "Pets - Hello Raylib (C++)");
    SetTargetFPS(60);

    ConfigureMacOsWindow();
    int monitor_w = GetMonitorWidth(0);
    int monitor_h = GetMonitorHeight(0);

    Flandre flan;
    flan.flan_position = {(screenWidth / 2) - 150, (screenHeight / 2) - 100};
    flan.LoadTextures();

    float timer = 0.0f;

    float animation_timer = 0.0f;
    int animation = 4; // Start with down.

    WindowDrag window_drag;
    
    while (!WindowShouldClose()) {
        timer += GetFrameTime();
       
        Vector2 jealousy = flan.flan_jealousy(monitor_w, monitor_h);
        if (jealousy.x == 1 /* left */) {
          flan.updateLookLeftFrames(timer);
        } else if (jealousy.y == 1 /* right */) {
          flan.updateLookRightFrames(timer);
        } else {
          animation_timer += GetFrameTime();
          float duration = 10.0f;
          if (animation == 4) {
            duration = 20.0f;
          }
          if (animation_timer >= duration) {
            animation_timer = 0.0f;
            timer = 0.0f;
            animation = (animation + 1) % 5;
          }

          switch (animation) {
            case 0:
              flan.updateIdleFrames(timer);
              break;
            case 1:
              flan.updateReachFrames(timer);
              break;
            case 2:
              flan.updateWaveFrames(timer);
              break;
            case 3:
              flan.updateHandToFaceFrames(timer);
              break;
            case 4:
              flan.updateDownFrames(timer);
              break;
          }
        }
                
        window_drag.Update();

        BeginDrawing();
        ClearBackground(BLANK);

        if (jealousy.x == 1) {
          flan.DrawLeft();
        } else if (jealousy.y == 1) {
          flan.DrawRight();
        } else {
          switch (animation) {
            case 0:
              flan.DrawFlandre();
              break;
            case 1:
              flan.DrawReach();
              break;
            case 2:
              flan.DrawWave();
              break;
            case 3:
              flan.DrawHandToFace();
              break;
            case 4:
              flan.DrawDown();
              break;
          }
        }

        EndDrawing();
    }
    
    flan.UnloadTextures();
    CloseWindow();
    return 0;
}
