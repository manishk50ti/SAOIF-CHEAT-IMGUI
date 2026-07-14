<div align="center">
  <h1>⚔️ SAOIF CHEAT IMGUI</h1>
  <p><strong>A feature-rich DLL injection cheat/hook for <em>Sword Art Online: Integral Factor</em></strong></p>
  <p>
    <img src="https://img.shields.io/badge/game-SAOIF-blue?style=flat-square" />
    <img src="https://img.shields.io/badge/tech-ImGui%20|%20kiero%20|%20MinHook-orange?style=flat-square" />
    <img src="https://img.shields.io/badge/release-v2.0-brightgreen?style=flat-square" />
  </p>
  <br>
  <img src="Screenshot_20.png" alt="Screenshot" width="700"/>
  <br><br>
</div>

---

## 📋 Features

### Player
| Feature | Description |
|---------|-------------|
| **God Mode** | Infinite HP — health is restored every frame |
| **Infinite SP** | SP is kept full at all times |
| **Infinite Max HP** | Sets max HP to 999,999 |
| **Super Recovery SP** | SP recovers instantly (0.01s wait / 999 recovery rate) |
| **Always Max HpRate** | Forces HP Rate to 100% |
| **Remove Debuffs** | Nullifies debuff speed/motion penalties |
| **Show Stats Bar** | Displays HP, SP, Level, and HP Rate on the menu |

### Movement
| Feature | Description |
|---------|-------------|
| **Custom Walk Speed** | Adjustable 0.5 – 50.0 |
| **Custom Run Speed** | Adjustable 0.5 – 80.0 |
| **Custom Dash Speed** | Adjustable 0.5 – 100.0 |
| **Custom Step Speed** | Adjustable 0.5 – 30.0 |
| **Super Gravity** | Custom gravity velocity & acceleration (-30 – 0) |
| **Always Grounded** | Forces grounded state, prevents falling |
| **No Clip** | Walk through walls (IsThroughWall = true) |
| **Ignore Move Input** | Freezes character position |

### Combat
| Feature | Description |
|---------|-------------|
| **No Cooldown** | Removes skill/burst/super-switch cooldowns |
| **One Hit Kill** | Sets all mob HP to 1 every frame |
| **Damage Multiplier** | Multiplies damage dealt to mobs (1x – 100x) |

### Buffs
| Feature | Description |
|---------|-------------|
| **Infinite Buff Time** | Sets all active buffs to infinite duration |
| **Auto Remove Debuffs** | Automatically removes debuffs (type 2) every frame |
| **Remove All Buffs** | One-click removal of all buffs/debuffs |
| **Remove Single Buff** | Remove a specific buff by its ID |
| **Live Buff List** | Real-time table of active buffs with ID, type, time, infinite status |
| **Click-to-Remove** | Remove any buff directly from the list by clicking its button |

### Visuals
| Feature | Description |
|---------|-------------|
| **FPS Counter** | Toggle on-screen framerate display |
| **Window Opacity** | Adjustable menu transparency |

### Debug
| Feature | Description |
|---------|-------------|
| **Pointer Display** | Shows playerBase, playerParam, buffController addresses |
| **Live Memory View** | Read HP, MaxHP, SP, Level, movement values in real time |
| **Force Refresh** | Manually re-resolve all pointers |

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| **INSERT** | Toggle menu open/close |

---

## 🛠️ Build

### Requirements
- Visual Studio 2022 (with C++ desktop workload)
- CMake 3.10+
- Windows SDK

### Steps
```bash
mkdir build && cd build
cmake .. -A x64
cmake --build . --config Release
```

The output DLL will be at `build/Release/SAO_Hook.dll`.

### Injection
Use any DLL injector (e.g. Extreme Injector, Process Hacker) to inject the DLL into `SAOIF.exe`.

---

## 📸 Screenshots

<div align="center">
  <img src="Screenshot_17.png" width="400" />
  <img src="Screenshot_18.png" width="400" />
  <br>
  <img src="Screenshot_19.png" width="400" />
  <img src="Screenshot_20.png" width="400" />
</div>

---

## ❗ Disclaimer

This project is for **educational and research purposes only**.  
Use at your own risk. The author is not responsible for any account bans or penalties.

---

## 🙏 Credits

- **LETHIMCOOK** — Original author and developer
- [ocornut / imgui](https://github.com/ocornut/imgui) — GUI framework
- [Rebzzel / kiero](https://github.com/Rebzzel/kiero) — DirectX 11 hooking
- [TsudaKageyu / minhook](https://github.com/TsudaKageyu/minhook) — Minimal hooking library
