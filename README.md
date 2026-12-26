# Collectibles on Map & Radar for GTA V
<img width="2560" height="1440" alt="screenshot" src="https://github.com/user-attachments/assets/2273e1f2-cf0e-4c8e-bfa1-9ab8676bf90c" />   

Displays and correctly tracks all collectibles in GTA V on map and radar.  

## Config

```
[Collectibles]
SpaceshipPart=true
LetterScrap=true
NuclearWaste=true
SubmarinePart=true
HiddenPackage=true
MonkeyMosaic=true
PeyotePlant=true
GoldenPeyote=true
EpsilonTract=true
UnderTheBridge=true
KnifeFlight=true
StuntJump=true

[Labels]
; Distinct names can create separate rows in the Story Mode map legend.
DetailedPeyoteLabels=false

[Keybinds]
; Virtual-key code for toggling all collectibles on/off
; Default: F11
; https://github.com/sepehrsohrabi/Decimal-Virtual-Key-Codes
ToggleKey=122
```

Golden peyote locations appear after collecting all 27 regular plants and
finishing The Last One. Grey means another weekday, yellow means today, and
green means today's time and weather match (05:30–08:00, FOGGY or XMAS).
Set GoldenPeyote=false to hide them.

After 27/27, regular peyote locations return with checkmarks. Epsilon
shows only the next tract. To show regular plant types and golden weekdays,
set DetailedPeyoteLabels=true. Story Mode may list each name separately.

## Credits

[ScriptHook](http://www.dev-c.com/gtav/scripthookv/) for template project and a way to call in-game scripts.  
[scrDbg](https://github.com/ShinyWasabi/scrDbg) for ASM decompiler.  
[CodeWalker](https://www.gta5-mods.com/tools/codewalker-gtav-interactive-3d-map) for a way to search through .rpf files.  
[Reient](https://github.com/Tsune-Reient) for testing.  
