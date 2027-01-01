# Space Invaders (SDL2)

Jednoduchá implementace hry Space Invaders v jazyce C s využitím knihovny SDL2.

## Vlastnosti
- Úvodní menu s výběrem obtížnosti (Lehká, Střední, Těžká)
- Ukládání a zobrazení nejlepších 5 skóre (`highscores.txt`)
- Střelba hráče s cooldownem (zobrazeným vlevo dole)
- Nepřátelé se pohybují v roji, střílí projektily a mohou mít více životů
- Bunkry pohlcující střely, které se postupně rozpadají
- Vlastní 5x5 bitmapový font (nevyžaduje externí `.ttf` soubory)

## Ovládání
- **Menu:** `Šipka nahoru/dolů` (nebo `W/S`) výběr obtížnosti, `Enter` start
- **Hra:** `Šipka vlevo/vpravo` (nebo `A/D`) pohyb, `Mezerník` střelba
- **Konec hry:** `R` restart kola, `Enter` návrat do menu, `Esc` ukončení

## Překlad a spuštění
```bash
make
./space_invaders