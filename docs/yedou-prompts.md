# 夜豆生图提示词（可直接复制）

夜豆（`yedou`）采用已确认的参考图造型。特征是近黑剪影、几乎相贴的奶白圆眼、灰绿耳内，以及贴地伸出后向上弯的细尾。

## 使用方法

1. 附上已经确认的 [角色设定图](../sprites/yedou/reference.png)，每次复制一个完整代码块。
2. 每张原稿从左到右、从上到下取帧，再拼为透明横条。每帧 512×512，落地帧的接地线为 y=480，侧面朝右。
3. 先拿坐姿校准头部尺寸。坐姿耳尖到脚底约 370 像素，走路鼻尖到尾端宽 340～440 像素。保留蹲伏、悬空和伸展的高度变化。
4. 鼻尖取蹭蹭中间帧、爪心取击掌最后一帧。自画浇花时，量第 4 帧壶嘴尖并写入 `anchors.spout`。

## 0. 角色设定图

```text
Use case: stylized-concept. Build a desktop-pet model sheet named Yedou DIRECTLY based on the user-supplied small black kitten pictured in Image 1. Image 1 is the controlling character reference. Reconstruct the visible frontal kitten faithfully in the top left panel: extremely simple almost-black head, a low broad gently curved forehead with two small triangular ears spreading diagonally out at the upper corners, understated pale moss/sage green ear interiors (sample the reference), a round narrowing lower cheek outline, two nearly adjacent enormous perfectly round cream-white eye disks with plain centered very large black round pupils, no eye sparkles, tiny or barely visible dark nose, no drawn whiskers and almost no mouth. Eye disks and ink black pupils carry the design. Body is narrow, small and compact under the round head, short nearly joined paws with subtle separators; there is no chest patch, scarf, collar or clothing. In the front view, a long slim black tail goes HORIZONTALLY along the ground to the right, before bending upward at its tip as in the user image; do not shorten the tail or make it into a question mark. Very restrained warm ink-black palette with minimal soft ink edge and just enough muted charcoal differentiation for a dark desktop. Preserve the original quiet curious expression and slightly idiosyncratic stance. The supplied blue backdrop and white ledge are scenery and must be removed; genuine alpha transparency everywhere outside silhouettes, no drop shadows. Draw six widely separated panels in two rows of three with balanced artboard margins. TOP: front sitting with tail to the right, strictly RIGHT-FACING standing side profile with its NOSE ON THE RIGHT and tail reaching LEFT, rear sitting. Match head scale and ground line in the three views. The side/rear are modest extrapolations of the front, no added distinctive design features. BOTTOM: three separate head-only expressions matching the supporting front view: watchful open eyes, one wink, content with both eyes closed as little curves. Every drawing fully visible, no labels or background. Aim for close fidelity to the tiny mascot in the actual image, especially the enormous unadorned eyes and green ear interiors.
```

## 基础动作

### 1. 坐着待机 → `idle_sit.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front on. Neutral sitting with eyes open and flat rightward tail; gently inhale; blink as two simple curved lines; reopen and let the tail tip settle. Keep both front paws grounded.

Make a transparent animation contact sheet for idle_sit: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 2. 走路 → `walk.png`（8 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Near front-paw contact; weight settles; hind paw passes; far front reaches; far front-paw contact; opposite weight settles; opposite hind paw passes; near front reaches. Natural cat walk with small head bob, loops.

Make a transparent animation contact sheet for walk: exactly 8 separate full-body poses, arranged in 4 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 4096×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 3. 叼纸条走路 → `walk_note.png`（8 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Use the identical eight phases as ordinary walk: near contact, settle, pass, far reach, far contact, settle, pass, near reach. A single small folded ivory note held in mouth throughout, no lettering; the note follows the head.

Make a transparent animation contact sheet for walk_note: exactly 8 separate full-body poses, arranged in 4 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 4096×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 4. 睡觉 → `sleep.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Rest curled low on its belly with tail tucked around the paws, eyes closed. Normal breathing, slight inhale, peak, slight exhale; grounded throughout.

Make a transparent animation contact sheet for sleep: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

## 闲时动作

### 5. 东张西望 → `look_around.png`（6 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front on. Eyes and head face forward; pupils glance left; head gently follows left; pupils move right first; head gently follows right; settle forward. Keep body seated.

Make a transparent animation contact sheet for look_around: exactly 6 separate full-body poses, arranged in 3 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 3072×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 6. 洗脸 → `groom.png`（6 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front three-quarter. Sit still; lift one front paw; lick the same paw with tiny subdued tongue; touch it to cheek; stroke down once; lower the same paw.

Make a transparent animation contact sheet for groom: exactly 6 separate full-body poses, arranged in 3 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 3072×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 7. 伸懒腰 → `stretch.png`（6 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Stand neutrally; slide forepaws forward; lower chest; deepest stretch with hips high; pull forepaws back; stand neutrally. Keep both forepaws on floor during the stretch.

Make a transparent animation contact sheet for stretch: exactly 6 separate full-body poses, arranged in 3 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 3072×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 8. 打哈欠 → `yawn.png`（5 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front on. Settle seated; lower eyelids and part mouth; small oval yawn; close mouth and eyes; reopen into neutral. Keep mouth subtle and head intact.

Make a transparent animation contact sheet for yawn: exactly 5 separate full-body poses, arranged in 3 equal columns by 2 equal rows, reading left to right then top to bottom. Leave the last cell entirely empty. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2560×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 9. 撒娇 → `love.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front on. Seated look up; lean head left with softened eyes; lean right with tail tip curling gently; settle. No hearts, the program draws effects.

Make a transparent animation contact sheet for love: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

## 互动和表情

### 10. 开心 → `happy.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front on. Seated anticipatory crouch; tiny upward hop with paws tucked; briefly suspended with gently closed happy eyes; soft seated landing, open eyes.

Make a transparent animation contact sheet for happy: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 11. 好奇 → `curious.png`（3 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front on. Seated look forward; move pupils a little to one side and perk ears; gently tilt head toward interest. No question mark.

Make a transparent animation contact sheet for curious: exactly 3 separate full-body poses, arranged in 3 equal columns by 1 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 1536×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 12. 惊讶 → `surprised.png`（3 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front on. Sitting neutral; eyes widen with pupils shrinking a little and ears perk; tiny recoil with a small muted O mouth. No motion marks.

Make a transparent animation contact sheet for surprised: exactly 3 separate full-body poses, arranged in 3 equal columns by 1 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 1536×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 13. 打招呼 → `wave.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front on. Sit and lift the same near forepaw once; wave it outward; wave it inward; lower it. Keep the other paw grounded.

Make a transparent animation contact sheet for wave: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 14. 敲门 → `knock.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Raise one front paw; extend it to tap an invisible door; retract halfway; return the same paw toward ground. No door.

Make a transparent animation contact sheet for knock: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

## 物理动作

### 15. 跳跃 → `jump.png`（5 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. 1 grounded crouch; 2 upward launch with forepaws reaching forward and up; 3 descending pose with forepaws angled toward the landing; 4 front paws contact; 5 settle. Runtime uses frames 2 and 3 for rise and descent, maintain a stable body pivot.

Make a transparent animation contact sheet for jump: exactly 5 separate full-body poses, arranged in 3 equal columns by 2 equal rows, reading left to right then top to bottom. Leave the last cell entirely empty. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2560×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 16. 下落 → `fall.png`（2 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Unsupported descent with body compact and paws below; reach forepaws down a little further with hind paws following. No ground contact or effects.

Make a transparent animation contact sheet for fall: exactly 2 separate full-body poses, arranged in 2 equal columns by 1 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 1024×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 17. 落地 → `land.png`（3 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Forepaws touch down; legs bend and chest lowers to absorb impact; return to stable standing with tail settling.

Make a transparent animation contact sheet for land: exactly 3 separate full-body poses, arranged in 3 equal columns by 1 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 1536×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 18. 被拎起 → `dangle.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front on. Hang the cat from an invisible grip at the nape. Fix the upright head and clearly show two bent forepaws in front of the belly and two separate hind paws hanging below the rump. Let the tail hang free diagonally downward. Frames: hang neutral; sway slightly left beneath the nape; pass center; sway slightly right. No hand or ground contact.

Make a transparent animation contact sheet for dangle: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

## 过渡动作

### 19. 坐下 → `sit_down.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Start in neutral standing; bend the hind legs; hips lower and tail follows; finish seated with both front paws planted.

Make a transparent animation contact sheet for sit_down: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 20. 起身 → `stand_up.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Start seated; lean weight forward onto forepaws; lift hips and straighten rear legs; end in the neutral standing profile used by the walk.

Make a transparent animation contact sheet for stand_up: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 21. 被撸 → `petted.png`（6 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front on. Sit neutral; ears lower slightly; blink; contented half-lidded eyes; relax shoulders; return seated neutral. No hands or effects.

Make a transparent animation contact sheet for petted: exactly 6 separate full-body poses, arranged in 3 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 3072×512 (individual frames 512×512; grounded foot baseline y=480).
```

## 穿梭、便签和传文件

### 22. 叼包裹走路 → `walk_parcel.png`（8 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Repeat the ordinary eight walk phases: near contact, settle, pass, far reach, far contact, settle, pass, near reach. Carry one small plain kraft-paper parcel by its loop; keep it attached and below the eye.

Make a transparent animation contact sheet for walk_parcel: exactly 8 separate full-body poses, arranged in 4 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 4096×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 23. 探头 → `peek.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Stay low on all fours; lean forward; extend head and nose to the right with eye visible; hold the peeking pose. No wall or cover.

Make a transparent animation contact sheet for peek: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 24. 贴便签 → `stick_note.png`（5 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Hold a small blank pale sticky note in mouth; transfer it to one front paw; extend the note with the same paw; press it against an invisible vertical surface; pull that paw back. No wall or text.

Make a transparent animation contact sheet for stick_note: exactly 5 separate full-body poses, arranged in 3 equal columns by 2 equal rows, reading left to right then top to bottom. Leave the last cell entirely empty. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2560×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 25. 委屈 → `sad.png`（3 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front on. Sit still; gaze down and tilt ears outward slightly; hold with low tail and a small downturned mouth. No tears or effects.

Make a transparent animation contact sheet for sad: exactly 3 separate full-body poses, arranged in 3 equal columns by 1 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 1536×512 (individual frames 512×512; grounded foot baseline y=480).
```

## 闲时玩耍

### 26. 打滚 → `roll.png`（6 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

front three-quarter. Sink onto one flank; curl paws gently; roll belly up; rotate to opposite flank; tuck paws under; finish in a low settled stance. Tail follows with a slight delay. Keep all four limbs attached and do not add limbs.

Make a transparent animation contact sheet for roll: exactly 6 separate full-body poses, arranged in 3 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 3072×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 27. 扑 → `pounce.png`（6 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Crouch low and fix gaze; shift weight back; spring forward; stretch both forepaws quietly toward an invisible target; forepaws make contact; settle low. Keep the body pivot stable and no target.

Make a transparent animation contact sheet for pounce: exactly 6 separate full-body poses, arranged in 3 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 3072×512 (individual frames 512×512; grounded foot baseline y=480).
```

## 宠物之间的互动

### 28. 蹭蹭 → `nuzzle.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Approach with relaxed muzzle; reach nose a little to the right; press nose and cheek forward gently in frame 3 with nose tip visible; pull back to neutral. No partner.

Make a transparent animation contact sheet for nuzzle: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 29. 邀玩 → `play_bow.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Stand alert; slide forepaws forward; bow with chest low and rump up; hold a playful bow, tail tip lifting a little. Rump remains above chest.

Make a transparent animation contact sheet for play_bow: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 30. 快跑 → `run.png`（6 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Gather with all paws close; push off from hind paws; stretch forward suspended; near front contact; hind paws swing underneath; gather for seamless loop. Natural feline gallop.

Make a transparent animation contact sheet for run: exactly 6 separate full-body poses, arranged in 3 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 3072×512 (individual frames 512×512; grounded foot baseline y=480).
```

### 31. 击掌 → `high_five.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Balance on supporting paws; raise one visible forepaw; bring the same paw forward; finish with that same raised paw fully extended toward the right and its contact center clearly drawn. No partner or effects.

Make a transparent animation contact sheet for high_five: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```

## 花园可选动作

### 32. 浇花 → `water.png`（4 帧）

```text
Draw the SAME night-black kitten Yedou in the attached approved six-panel model. Ink-black warm silhouette, nearly touching cream eye disks with solid dark pupils, muted sage green in small outward-leaning ears, tiny subtle nose, narrow body and a long slim tail with a gently upturned tip. Keep whiskers, highlights, and outlines understated as in the source. No scarf, collar, or clothing. Flat cutout cartoon. Match anatomy, flat palette and head scale throughout.

right profile. Sit on haunches holding a round teal #5FA8A0 watering can with both front paws, a dark-brown edge, top handle and long narrow spout extending right. 1 lift can; 2 start to tilt; 3 tip spout about 35 degrees down-right; 4 hold that angle with a happy blink. Do not draw any water, flowers or drops. The tip must be identifiable in frame 4.

Make a transparent animation contact sheet for water: exactly 4 separate full-body poses, arranged in 2 equal columns by 2 equal rows, reading left to right then top to bottom. Center each pose in its cell with widely separated transparent gutters, consistent head size, clear paw placement, and show all ears, paws and tail. Grounded frames share the local foot level. No panel lines, floor, shadow, labels or visual effects. Real transparent alpha. Final exported strip is 2048×512 (individual frames 512×512; grounded foot baseline y=480).
```
