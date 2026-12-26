/*
        THIS FILE IS A PART OF GTA V SCRIPT HOOK SDK
                                http://dev-c.com
                        (C) Alexander Blade 2015
*/

#include "collectibles/collectibles.h"
#include "config.h"
#include "script.h"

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
  if (info.isAccessible && !info.isAccessible()) {
    RemoveCollectibleBlips(info);
    return;
  }

  const bool golden =
      &info == &allCollectibles[static_cast<int>(CollectibleKind::GoldenPeyote)];
  const int today = golden ? TIME::GET_CLOCK_DAY_OF_WEEK() : -1;
  const int todayColor = golden && GoldenPeyoteWeatherAndTime() ? 2 : 66;

  for (int i = 0; i < info.blips.size(); i++) {
    bool collected = info.isCollected && info.isCollected(i);

    if (!collected && info.enabled) {
      if (info.blips[i] == 0) {
        Blip blip = UI::ADD_BLIP_FOR_COORD(info.coords[i][0], info.coords[i][1],
                                           info.coords[i][2]);
        UI::SET_BLIP_SPRITE(blip, info.spriteId);
        UI::SET_BLIP_COLOUR(blip, info.colorId);
        UI::SET_BLIP_SCALE(blip, 0.75f);
        UI::SET_BLIP_AS_SHORT_RANGE(blip, TRUE);
        if (golden) {
          UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME(const_cast<char *>("STRING"));
          UI::_ADD_TEXT_COMPONENT_STRING(const_cast<char *>(info.name));
        } else {
          UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME(const_cast<char *>(info.name));
        }
        UI::END_TEXT_COMMAND_SET_BLIP_NAME(blip);
        info.blips[i] = blip;
      }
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
