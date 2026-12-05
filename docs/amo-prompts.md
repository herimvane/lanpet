# 阿沫生图提示词

阿沫是爱双爪捧东西的小水獭。画风沿用 Q 版日系卡通，标志是奶白的圆口鼻、杏黄三角领巾和渐细的深色尾尖。

## 使用方法

1. 先用第 0 条生成 `reference.png`。生成动作时附上这一张设定图，每次使用下面一个代码块。
2. 生图采用分行的等距格子，方便模型留好每帧的间距。成包时按从左到右、从上到下的顺序分格，再依次摆成一条透明 PNG。每帧 512×512，支撑脚的基准线在 y=480。腾空帧按动作保留高度。朝右的动作由程序镜像。
3. 每个标题标了最终长条图的尺寸和文件名。重做蹭蹭或击掌时，在实际帧内重新量接触点，原点为单帧左上角。

## 0. 角色设定图 → `reference.png`

```text
Use case: stylized-concept. Transparent wide model turnaround sheet for Amo, an original cheerful young river otter desktop pet. Exactly two rows of three separated isolated views, with transparent gaps. Upper row reads left to right: full FRONT seated holding both short front paws together at lower chest; strict RIGHT-facing full body quadrupedal side view with complete tapered long tail trailing LEFT, and nose to RIGHT; full BACK seated with tail root visible. Lower row three smaller heads and neckerchiefs: curious serious round eyes, happy squinting smile, puzzled little tilt with raised brow. No grid, labels, props, scenery, shadow, glow, or lettering. Match character across views, notably very small ROUND ears flat against top sides, broad round cheek line with very short blunt nose, two plump pale muzzle pads, stout compact belly, short rounded paws, strong thick-based tail narrowing steadily to rounded dark tip. Character tall head ~55% of seated height. Warm chestnut #A87354 coat, creamy ivory #F8E8D0 over both muzzle pads and continuous down throat and breast, dark chestnut #744D3C ears and tail tip, solid APRICOT GOLD #E6B65C triangular neckerchief under chin with rear knot. Dark round eyes, two tiny eyeshine dots on each open eye, subtle warm blush. Flat uniform matte solid shapes. Clean BOLD thick warm dark brown #50362E ink outlines, comparable to polished Japanese chibi sticker art. Outer strokes must be conspicuously thick and continuous even around the tips of the ears and tail: around 3.5-4 percent of the character's standing height, using rounded joins, to remain visible after strong downsampling, same stroke weight across figures. Gentle plain cel shading max one slight shade. True transparent background.
```

---

## 第一批 · 必需动作

### 1. 坐着待机 → `idle_sit.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Front seated facing viewer, both forepaws naturally held close at chest. 1 calm eyes open, 2 slight inhale, 3 brief blink and quiet tail-tip flick, 4 open eyes back to pose 1.
```

### 2. 走路 → `walk.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 8 separate full-body figures in exactly 4 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Full strict right profile, natural low quadruped otter walk with eight visibly distinct poses: 1 near forepaw contacts; 2 weight forward and far rear paw lifting; 3 far forepaw swings past; 4 far forepaw contacts and far rear paw follows; 5 near rear paw follows and body shifts; 6 near forepaw lifts; 7 near forepaw extends; 8 near forepaw about to touch. Low tail trails with slight flowing arc. The entire character fits each cel, tail tips never touch other silhouettes. Keep the tail compact enough to preserve the old pet pack’s safe margins.
```

### 3. 跳跃 → `jump.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 5 separate full-body figures in exactly 3 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Leave the last (bottom-right) cell completely empty and transparent. Strict right profile. 1 deep crouch; 2 ascending, forepaws reaching upward and body angled nose-up, rear paws push backward; 3 descending, nose slightly down and front paws reach down; 4 forepaws touch and rear paws approach; 5 four feet planted. Full tail shows in each pose.
```

### 4. 下落 → `fall.png`（2 帧）

最终条图为 1024×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 2 separate full-body figures in exactly 2 columns and 1 row. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile, two suspended poses: 1 four paws slightly apart, forepaws reaching diagonally down as face looks right; 2 forelegs reach more downward, rear paws tuck inward slightly. No contact, no ground, long tail visible.
```

### 5. 落地 → `land.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 3 separate full-body figures in exactly 3 columns and 1 row. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile. 1 front paws touch and rear paws are still raised; 2 both sets contact and bend deeply, chest dips; 3 relaxed neutral quadruped stance, tail swings to rest. Show distinct easy-to-read silhouettes.
```

### 6. 被拎起 → `dangle.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict front view, suspended by an implied scruff support, head at fixed height, four visible rounded paws droop naturally and tail dangles behind one side. 1 neutral, 2 lower body drifts slightly screen-left, 3 through center with opposite paw sway, 4 slightly screen-right. Only the animal, no support visible.
```

### 7. 敲门 → `knock.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile. 1 low rear feet planted, near forepaw lifting to chest, 2 extend near forepaw horizontally toward an invisible door at right, 3 pull it half back, 4 tuck it ready to tap again. No door or effects. Right-facing throughout.
```

### 8. 开心 → `happy.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Front view only, a little vertical hop. 1 cheerful crouch palms near belly, 2 springs up with round eyes and forepaws opening out, 3 airborne at apex with closed crescent eyes and smiling open mouth, 4 back down on paws, knees bent. Keep scarf attached.
```

---

## 第二批 · 推荐动作

### 9. 坐下 → `sit_down.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile. 1 neutral on four paws, 2 rear knees folding and body weight shifts back, 3 hindquarters down while chest rises, 4 seated and front paws close. Complete tail each pose.
```

### 10. 起身 → `stand_up.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile. 1 seated with forepaws close, 2 lean forward and plant forepaws, 3 lift rump and unbend rear legs, 4 fully standing on four paws.
```

### 11. 睡觉 → `sleep.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile, compact curled low sleeping pose with tail curled in front of rear paws and near forepaws tucked. 1 fully resting eyes closed, 2 small chest lift, 3 breath top, 4 relax back down. No sleep symbols, no pillow.
```

### 12. 打哈欠 → `yawn.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 5 separate full-body figures in exactly 3 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Leave the last (bottom-right) cell completely empty and transparent. Front seated. 1 sleepy eyes half shut, mouth closed, 2 chin lifts and mouth opens, 3 mouth fully yawning eyes shut, 4 yawn subsides, 5 closed mouth and eyes return to normal. Both paws near lower belly.
```

### 13. 洗脸 → `groom.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 6 separate full-body figures in exactly 3 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Front seated otter washing its own face with both paws. 1 two paws rise, 2 both touch muzzle, 3 rub outward over the cream cheeks with eyes closed, 4 bring paws back in to muzzle, 5 one last cheek rub, 6 both paws lower to belly. No water or tools.
```

### 14. 伸懒腰 → `stretch.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 6 separate full-body figures in exactly 3 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile side stretch. 1 neutral standing, 2 front paws reaching right, 3 chest sinks and tail extends left, 4 deepest stretch with hindquarters raised and eyes squinting, 5 chest lifts and paws pull back, 6 neutral standing again.
```

### 15. 东张西望 → `look_around.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 6 separate full-body figures in exactly 3 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Front-facing seated torso throughout. 1 straight ahead, 2 eyes glance screen-left, 3 head looks slightly left, 4 head back centered, 5 eyes glance screen-right, 6 head looks slightly right. Keep paw placement fixed. No more than a slight angle of turn.
```

### 16. 撒娇 → `love.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Front seated. 1 slight smile, 2 put both front paws together at chest and lean forward, 3 close eyes and press joined paws gently to one cheek, 4 reopen eyes with a warm smile. No heart symbols or effects.
```

### 17. 被摸头 → `petted.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 6 separate full-body figures in exactly 3 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Front seated slow loop. 1 content half-lidded eyes, 2 tilt head into an implied petting touch, 3 crescent eyes and smiling, 4 head lowers a little as shoulders relax, 5 head eases back to center, 6 half-lidded as in first. No person or hand visible.
```

### 18. 探头 → `peek.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right side view. 1 body crouches with neck retracted, 2 head rises and begins poking forward to the right, 3 nose reaches furthest right and eyes round, 4 face retracts slightly. Entire character visible without clipping, no edge or object.
```

### 19. 贴便签 → `stick_note.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. Keep Amo exactly as in the attached otter turnaround: brown body with creamy muzzle and belly, small ROUND ears, long tapered dark-tipped tail, bold dark brown outline and yellow neckerchief. Every figure is seen in STRICT 90-DEGREE RIGHT PROFILE WITH ONLY ONE EYE VISIBLE, one near ear, nose pointing to the right. Do not show a frontal face in ANY of the five frames. Exactly five equally sized isolated complete figures. Use a regular 3-column, 2-row grid: 3 poses above, 2 poses below and blank lower-right. No marked grid. Reading order: 1 stands on rear paws and holds one pale yellow square scrap of paper against chest with both visible short forepaws; 2 lifts the paper in front, nose and chest still point right; 3 holds it out level, forepaws extended to the right to press the paper forward against an invisible plane; 4 pats the paper toward the right with the near forepaw while the far forepaw drops; 5 lowers forepaws and looks UP and RIGHT, no paper in final frame. Every grounded paw stays at the same ground height, tail stays visible toward left, each figure fully isolated in its own grid cell. The paper is tiny, blank, no text. 100% transparent background. No actual wall, drop shadow, effects, lettering or panel lines.
```

### 20. 叼纸条走路 → `walk_note.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 8 separate full-body figures in exactly 4 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile, a cheerful hind-foot shuffle while holding one small blank light-yellow paper note securely at the chest with both forepaws. 1 near hindfoot ahead touches, 2 forward weight shift, 3 far hindfoot passes, 4 far hindfoot extends, 5 far hindfoot touches, 6 reverse weight shift, 7 near hindfoot passes, 8 near hindfoot extends. Only one note in each cel; entire character and tail visible.
```

### 21. 叼包裹走路 → `walk_parcel.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 8 separate full-body figures in exactly 4 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile, same jaunty hind-foot shuffle while holding one tiny rectangular kraft paper parcel visibly with both front paws and elbows low. 1 near hindfoot touches ahead, 2 weight moves forward, 3 far hindfoot passes, 4 far foot extends, 5 far hindfoot touches, 6 weight shifts, 7 near hindfoot passes, 8 near foot extends. Parcel is plain small warm paper box with fold lines but zero labels, steady at chest, whole tail visible.
```

### 22. 打招呼 → `wave.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Front seated. 1 lift own left forepaw (screen-right), 2 turn paw pad forward and tilt outward, 3 tilt inward smiling, 4 hold paw between those positions ready to repeat. Other forepaw remains low.
```

### 23. 好奇 → `curious.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 3 separate full-body figures in exactly 3 columns and 1 row. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Front seated torso, 1 small raise of the eyebrows, 2 muzzle tilts a little and eyes round, 3 head tilts further toward screen-right with bright curious eyes, paws and seat remain stable. One mild angle, still facing viewer.
```

### 24. 惊讶 → `surprised.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 3 separate full-body figures in exactly 3 columns and 1 row. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Front facing. 1 calm sitting, 2 small flinch upward, front paws rise and eyes round, 3 sit back down with round open mouth and both forepaws held against chest. No effects.
```

---

## 第三批 · 可选动作

### 25. 委屈 → `sad.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 3 separate full-body figures in exactly 3 columns and 1 row. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Front seated. 1 smile fades and gaze lowers, 2 shoulders tuck and brows rise at center, 3 small downturned mouth with both paws closed together at belly. No floating tears or signs.
```

### 26. 打滚 → `roll.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 6 separate full-body figures in exactly 3 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile with head staying toward RIGHT throughout the body-axis roll, 1 belly low, 2 roll onto side, 3 roll onto back clearly belly-up with paws folded over belly, 4 roll past the back to the other side, 5 return to belly, 6 push up into seated right profile. Tail contained in each cell.
```

### 27. 扑 → `pounce.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 6 separate full-body figures in exactly 3 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile. 1 chest lowered and forepaws stretch ahead, 2 rear legs coil, 3 rear paws push away from ground, 4 fully airborne stretched to the right, 5 forepaws angle down, 6 land with forepaws spread and hind paws following. No victim, object or effects.
```

---

## 第四批 · 宠物互动

### 28. 蹭蹭 → `nuzzle.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile and quadrupedal, 1 slight lean to right, 2 neck extends with eyes smiling closed, 3 hold extended with dark little nose at the exact rightmost pixel of the entire silhouette and all paws below the nose, 4 retract slightly. Contact is only the blunt nose tip. No other pet, hearts, or props.
```

### 29. 邀玩 → `play_bow.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right side view. 1 stretch forepaws forward and begin lowering chest, 2 low chest and clearly higher rump, 3 eager little chest bounce and tail swish up, 4 repeat the bow pose between the first two. All feet at the same ground height and no special effects.
```

### 30. 快跑 → `run.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 6 separate full-body figures in exactly 3 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right profile speedy gallop. 1 forepaws tuck and hind paws gather beneath, 2 rear legs push and front paws reach right, 3 visibly airborne with near-horizontal trunk, paws extended right and left and tail trails, 4 front paws make first contact, 5 rear legs gather and forelegs release, 6 rear paws contact ready to repeat. No speed lines. Whole tail visible in each pose.
```

### 31. 击掌 → `high_five.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce tight, faithful game animation for the SAME original young otter Amo in the supplied visual model reference. Repeat the SAME face proportions, warm chestnut brown coat, creamy muzzle and chest, tiny round otter ears, solid apricot-gold triangular scarf, long tapered chestnut-tipped tail, paws, and style across every pose. No watercolor or gradients. Deliberately BOLD and thick continuous dark brown studio drawing outline, like the reference but slightly thicker: outline about 3.5–4 percent of the silhouette height, even around the paws and tail, drawn with rounded joins. Keep outer outline thick at the 150 px display size. Unobstructed transparency, no painted grid or outlines around cells, no text, no shadows or decorations. Only the requested animal and, for carrying actions, exactly one explicitly requested prop in each applicable frame. Keep the paws, face, body and tail complete in each separate cel and leave clearly transparent gutters so the silhouettes never touch. Generate ONLY 4 separate full-body figures in exactly 2 columns and 2 rows. Pose order reads left-to-right, then the next row. Equal energy, scale and margins in each pose. Strict right-facing profile. 1 stand on all fours, 2 lift front body onto hind feet, 3 start raising the single near forepaw forward and upward, 4 hold the near forepaw high well AHEAD OF THE ENTIRE NOSE silhouette, distinctly raised with rosy paw pad clearly visible facing screen-right, other forepaw stays against chest. No flash, props, or other pet.
```

---

## 成图后的接触点

- `nuzzle.png` 第 3 帧取朝右最前方的鼻尖，实测为 `[462, 277]`。
- `high_five.png` 第 4 帧取伸出的前爪爪心，实测为 `[418, 245]`。
- 当前版本支持正面贴脸。`idle_sit.png` 第 3 帧的画面右侧脸颊取 `[389, 244]`，避开突出的胡须。
- `dangle.png` 后颈抓点取 y=229，侧面站姿去掉尾巴后的身体半宽取 151 像素。以上数值已写入 `pet.json`。

```powershell
lanpet.exe --check-pet .\amo --render-sheet .\amo-check.png
```
