/*
        THIS FILE IS A PART OF GTA V SCRIPT HOOK SDK
                                http://dev-c.com
                        (C) Alexander Blade 2015
*/

#include "collectibles/collectibles.h"
#include "config.h"
#include "script.h"
#include <cstring>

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
        UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME(const_cast<char *>("STRING"));
        UI::_ADD_TEXT_COMPONENT_STRING(const_cast<char *>(entry.title));
        UI::END_TEXT_COMMAND_SET_BLIP_NAME(blip);
        return;
      }
    }
  }
  UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME(const_cast<char *>(key));
  UI::END_TEXT_COMMAND_SET_BLIP_NAME(blip);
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
        SetBlipName(blip, info.name);
        info.blips[i] = blip;
      }
      // The final plant can already have a blip when the flag changes.
      if (peyote)
        invoke<Void>(0x74513EA3E505181E, info.blips[i], replay); // SHOW_TICK_ON_BLIP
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
