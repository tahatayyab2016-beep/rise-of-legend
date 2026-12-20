RISE OF LEGENDS — UE5 STARTER PROTOTYPE

What is included
- C++ Unreal Engine project scaffold
- Basic third-person character movement
- First-person / third-person camera toggle (V)
- Keyboard and mouse input mappings
- Starter GameMode

Important
This is NOT the finished GTA/COD-style game. It is the first code foundation.
It does not yet include city art, vehicles, missions, online multiplayer, menus,
voice acting, or optimized Android builds.

Requirements
- A Windows PC that can run your chosen Unreal Engine 5 version
- Epic Games Launcher + Unreal Engine 5
- Visual Studio 2022 with the "Game development with C++" workload
- Enough disk space for UE5 and project assets

How to open
1. Extract the ZIP to a normal folder (not inside the ZIP).
2. Right-click RiseOfLegends.uproject and choose Generate Visual Studio project files.
   If that option is missing, open the .uproject with Unreal Engine and let it
   create project files, or use the Unreal project browser.
3. Open RiseOfLegends.sln in Visual Studio and build the Development Editor
   configuration for Win64.
4. Open RiseOfLegends.uproject in Unreal Engine.
5. Create a level, add a PlayerStart, and set the GameMode to RLGameMode
   (or make RLGameMode the project's default GameMode in Project Settings).
6. Press Play. WASD moves, mouse looks, Space jumps, V switches camera.

Note
The project uses classic input mappings for a compact starter. If your UE5
template uses Enhanced Input, these bindings can be migrated later.
No third-party assets are included.
