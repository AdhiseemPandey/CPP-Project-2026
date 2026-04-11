# 🚀 QUICK START GUIDE

## 5-Minute Setup

### Windows
```batch
verify-setup.bat
npm run dev
```
Open http://localhost:5173 in your browser

### Mac/Linux
```bash
chmod +x verify-setup.sh
./verify-setup.sh
npm run dev
```
Open http://localhost:5173 in your browser

---

## Play the Game

1. **Select a Piece**: Click on any piece
2. **See Valid Moves**: Highlighted squares show where you can move
3. **Move**: Click on a highlighted square
4. **Get a Hint**: Click "Hint" button for AI suggestions
5. **Undo**: Click "Undo" to take back a move
6. **Switch Games**: Use the dropdown to switch between Chess and Checkers

---

## Deploy to Production

### Option 1: Vercel (Easiest - 1 Click)
```bash
git push origin main
```
Automatic deployment to production ✅

### Option 2: Docker
```bash
docker-compose up app
```
Visit http://localhost:3000

### Option 3: Traditional Host
```bash
npm run build
# Upload dist/ folder to your hosting
```

---

## Files You Care About

- **To Edit Game**: `game.js`
- **To Edit Styling**: `styles.css`  
- **To Deploy**: Read `DEPLOYMENT.md`
- **Before Launch**: Use `DEPLOYMENT-CHECKLIST.md`
- **Full Guide**: `README-PRODUCTION.md`

---

## Troubleshooting

**Game won't start?**
→ Clear browser cache and try Incognito mode

**Build fails?**
→ Run `verify-setup.bat` or `./verify-setup.sh`

**Docker won't run?**
→ Ensure Docker Desktop is running

**Deployment fails?**
→ Check `DEPLOYMENT-CHECKLIST.md`

---

## ✅ What Was Fixed

1. **Pieces can now move** ✓
2. **AI hints work properly** ✓
3. **Move history records & replays** ✓

Ready to deploy! 🎉
