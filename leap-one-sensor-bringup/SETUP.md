# Pushing to GitHub

```bash
cd path/to/this/folder

git config user.name "Atharva"
git config user.email "your-github-email@example.com"   # must match GitHub or
                                                        # commits won't link to you

git init
git add .
git commit -m "Sensor bring-up: SCD41 and SEN0193 passing, TDS partial"
git branch -M main
git remote add origin https://github.com/<your-username>/leap-one-sensor-bringup.git
git push -u origin main
```

Create the repo on github.com first — **no** README/gitignore/license, they exist here.

## For whoever merges this into the main structure

**Fork it or add it as a remote.** Copy-pasting the files loses the commit history and authorship, which matters for ERC documentation.

```bash
git remote add bringup https://github.com/<username>/leap-one-sensor-bringup.git
git fetch bringup
```

## Workflow

- One branch per sensor: `sensor/05-ds18b20`
- Commit raw CSV logs to each sensor's `data/` — they're the evidence behind the reports
- Update the status table in the root README as sensors pass
- File an issue per blocker so parts orders and unknowns are tracked, not remembered

## Issues worth filing on day one

1. MQ-137 datasheet missing — blocks sensor 09
2. pH probe SKU unknown — blocks sensor 10
3. Parts order ~€50 — blocks sensors 05–09
4. SEN0193 fixed-depth mount
5. Soil EC method decision: 1:5 extract vs RS485 probe
