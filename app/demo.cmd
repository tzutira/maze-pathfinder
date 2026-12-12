@echo off
setlocal
"%~dp0maze.exe" --demo --width 12 --height 8 --generator kruskal --solver astar --seed 42
echo.
pause
