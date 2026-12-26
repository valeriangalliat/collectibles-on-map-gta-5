/*
        THIS FILE IS A PART OF GTA V SCRIPT HOOK SDK
                                http://dev-c.com
                        (C) Alexander Blade 2015
*/

#include "collectibles/collectibles.h"
#include "config.h"
#include "script.h"
#include <cstring>

static void SetLiteralName(Blip blip, const char *text) {
  UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME(const_cast<char *>("STRING"));
  UI::_ADD_TEXT_COMPONENT_STRING(const_cast<char *>(text));
  UI::END_TEXT_COMMAND_SET_BLIP_NAME(blip);
}

// Only English uses these capitalization rules. Preserve the original text
// keys for other languages, including the built-in Package label.
static void SetBlipName(Blip blip, const char *key) {
  static const struct {
    const char *key;
    const char *title;
  } titles[] = {
      {"NUM_HIDDEN_PACKAGES_1", "Spaceship Part"},
      {"NUM_HIDDEN_PACKAGES_0", "Letter Scrap"},
      {"NUM_HIDDEN_PACKAGES_3", "Nuclear Waste"},
      {"NUM_HIDDEN_PACKAGES_4", "Submarine Part"},
      {"NUM_HIDDEN_PACKAGES_6", "Monkey Mosaic"},
      {"NUM_HIDDEN_PACKAGES_5", "Peyote Plant"},
      {"NUM_HIDDEN_PACKAGES_2", "Epsilon Tract"},
      {"SC_MSC_BRG", "Under the Bridge"},
      {"SC_MSC_KFT", "Knife Flight"},
      {"SC_MSC_STJ", "Stunt Jump"},
  };

  if (invoke<int>(0x2BDD44CC428A7EAE) == 0) { // GET_CURRENT_LANGUAGE
    for (const auto &entry : titles) {
      if (strcmp(key, entry.key) == 0) {
        SetLiteralName(blip, entry.title);
        return;
      }
    }
  }
  UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME(const_cast<char *>(key));
  UI::END_TEXT_COMMAND_SET_BLIP_NAME(blip);
}

static bool GoldenPeyoteWeatherAndTime() {
  const int seconds = TIME::GET_CLOCK_HOURS() * 3600 +
                      TIME::GET_CLOCK_MINUTES() * 60 + TIME::GET_CLOCK_SECONDS();
  if (seconds <= 19800 || seconds > 28800) // (05:30:00, 08:00:00]
    return false;

  Hash from = 0, to = 0;
  float blend = 0;
  GAMEPLAY::_GET_WEATHER_TYPE_TRANSITION(&from, &to, &blend);
  static const Hash fog = GAMEPLAY::GET_HASH_KEY(const_cast<char *>("FOGGY"));
  static const Hash snow = GAMEPLAY::GET_HASH_KEY(const_cast<char *>("XMAS"));
  return (blend <= 0.5f && (from == fog || from == snow)) ||
         (blend >= 0.5f && (to == fog || to == snow));
}

void AddCollectibleBlips(CollectibleInfo &info) {
  // animal_controller bypasses the individual pickup masks after 27/27.
  const bool peyote =
      &info == &allCollectibles[static_cast<int>(CollectibleKind::PeyotePlants)];
  bool replay = false;
  if (peyote) {
    const auto *complete = getGlobalPtr(GetConfig().computedOffset + 144);
    replay = complete && *complete == 1;
  }

  if (info.isAccessible && !info.isAccessible()) {
    RemoveCollectibleBlips(info);
    return;
  }

  const bool golden =
      &info == &allCollectibles[static_cast<int>(CollectibleKind::GoldenPeyote)];
  const int today = golden ? TIME::GET_CLOCK_DAY_OF_WEEK() : -1;
  const int todayColor = golden && GoldenPeyoteWeatherAndTime() ? 2 : 66;

  const bool sequential =
      &info == &allCollectibles[static_cast<int>(CollectibleKind::EpsilonTracts)];
  bool foundNext = false;
  for (int i = 0; i < info.blips.size(); i++) {
    bool collected = !replay && info.isCollected && info.isCollected(i);

    // Only the first missing tract exists. Still visit later slots to clear
    // their old markers when loading a save with less progress.
    if (!collected && info.enabled && !(sequential && foundNext)) {
      foundNext = true;
      if (info.blips[i] == 0) {
        Blip blip = UI::ADD_BLIP_FOR_COORD(info.coords[i][0], info.coords[i][1],
                                           info.coords[i][2]);
        UI::SET_BLIP_SPRITE(blip, info.spriteId);
        UI::SET_BLIP_COLOUR(blip, info.colorId);
        UI::SET_BLIP_SCALE(blip, 0.75f);
        UI::SET_BLIP_AS_SHORT_RANGE(blip, TRUE);
        if (golden) {
          static const char *const names[] = {
              "Golden Peyote: Sunday", "Golden Peyote: Monday",
              "Golden Peyote: Tuesday", "Golden Peyote: Wednesday",
              "Golden Peyote: Thursday", "Golden Peyote: Friday",
              "Golden Peyote: Saturday"};
          SetLiteralName(blip, GetConfig().detailedPeyoteLabels ? names[i] : info.name);
        } else if (peyote && GetConfig().detailedPeyoteLabels) {
          SetLiteralName(blip, i < 15 ? "Peyote Plant: Land"
                               : i < 21 ? "Peyote Plant: Bird"
                                        : "Peyote Plant: Aquatic");
        } else {
          SetBlipName(blip, info.name);
        }
        info.blips[i] = blip;
      }
      // The final plant can already have a blip when the flag changes.
      if (peyote)
        invoke<Void>(0x74513EA3E505181E, info.blips[i], replay); // SHOW_TICK_ON_BLIP
      if (golden)
        UI::SET_BLIP_COLOUR(info.blips[i], i == today ? todayColor : info.colorId);
    } else if (info.blips[i] != 0) {
      UI::REMOVE_BLIP(&info.blips[i]);
      info.blips[i] = 0;
    }
  }
}

void RemoveCollectibleBlips(CollectibleInfo &info) {
  for (int i = 0; i < info.blips.size(); i++) {
    if (info.blips[i] != 0) {
      UI::REMOVE_BLIP(&info.blips[i]);
      info.blips[i] = 0;
    }
  }
}

void RemoveAllCollectibleBlips() {
  for (int i = 0; i < allCollectibles.size(); i++) {
    RemoveCollectibleBlips(allCollectibles[i]);
  }
}
