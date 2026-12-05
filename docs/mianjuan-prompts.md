# 绵卷生图提示词（可直接复制）

绵卷（`mianjuan`）是一只安静好奇的小绵羊。奶白大块卷毛、燕麦色脸、小豆眼、左右垂耳和短分趾蹄。设定图下排示范了走路、单蹄敲门和双蹄捧壶。

## 使用方法

1. 每次复制一个完整代码块，并附上 [已确认的角色设定图](../sprites/mianjuan/reference.png)。
2. 按从左到右、从上到下切分为透明横条。每帧 512×512，着地蹄底线 y=480，标准侧面朝右。
3. 先用坐姿校准脸和羊毛轮廓的比例，以约 370 像素的坐姿作为尺度基准。动作整组共用一个缩放比例，保留起伏和俯身的高度差。
4. 蹭蹭中间帧量鼻尖，击掌末帧量举起的蹄心，浇水和收获在各自末帧量壶嘴和两蹄之间的位置。

## 0. 角色设定图

```text
Use case: stylized-concept. Draw an original young domestic sheep desktop-pet character model sheet, nickname Mianjuan, visually unmistakable as a woolly lamb. Cute restrained Japanese chibi flat cartoon. Warm cream wool #F4EDDD made from a handful of big soft scallops, an oat beige face and short legs #C7A589, small warm brown oval dot eyes with no white or shine, a tiny deep-brown Y-shaped sheep nose and subtle relaxed mouth, floppy wide ears sticking out to both sides with dusty rose insides, one loose curl of fleece on the forehead, rounded soft mushroom-brown #584039 outlines. Small natural woolly rump tail, no horns, collar, scarf, garments, or decorations. Keep wool shape airy and broad, round squat barrel body. Short visible legs should extend below the wool, four total, small chocolate-taupe split hooves with a visible center notch, no fingers, and enough joint articulation to shift weight and lift the forelegs. Face not fluffy, cheeks softly rounded. Minimal detailing, big simple blocks of matte color, one flat shadow at most. Gentle curious character, not baby-talk, clean readability at 150 pixels.
Nine well-separated drawings arranged in exact 3 columns by 3 rows, generous transparent gutters and margins. TOP ROW full front sitting like a young lamb on its haunches, full strict right-facing quadruped standing profile, full back sitting showing the tiny woolly tail. Full views same head and body scale and matching grounded baseline. MIDDLE ROW three whole head expressions with ears visible: neutral and softly alert, curious slight head tilt with one ear perked, happily closed eyes. BOTTOM ROW three full strict RIGHT-facing studies of the same lamb, matching the scale used in the top row: (1) gentle walking with four anatomically attached legs, clearly alternating short legs and at least two grounded hooves; (2) standing on the other three legs while the single nearest forehoof is raised and extended forward to lightly knock, no door; (3) sitting securely with hind legs grounded and BOTH short front limbs hugging one small round matte teal #5FA8A0 watering can against the chest, supporting it from both sides, no fingers; thin spout points right, no water. The watering can is the only prop. True transparent background, no floor, shadow, labels, text, numbers, cell outlines, frame, objects or decorative effects.
```

## 基础动作

### 1. 坐着待机 → `idle_sit.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front on. Front-seated on hindquarters with two separate forehooves in the center and two hind hooves outside. 1 neutral, 2 very subtle breathing that lifts the fleece minutely, 3 gentle blink, 4 return to neutral. Feet stay in place.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

### 2. 走路 → `walk.png`（8 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Natural short four-beat lamb walk. 1 near forehoof contact; 2 weight transfer; 3 opposite hind leg swinging through; 4 far forehoof reaching; 5 far forehoof contact; 6 opposite weight transfer; 7 near hind leg swinging through; 8 near forehoof reaches. Keep ears and fleece shape consistent with little bob, same body height.

One real transparent animation contact sheet, exactly 8 fully separate complete figures, 4 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 4096×512, 512×512 per frame, grounded hoof line y=480.
```

### 3. 叼纸条走路 → `walk_note.png`（8 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. A single small folded pale note held gently in its mouth below the face. Same eight four-beat lamb walk poses: near forehoof contact, transfer, hind hoof passes, far forehoof reaches, far contact, opposite transfer, near hind hoof passes, near forehoof reaches. Stable contact, no lettering.

One real transparent animation contact sheet, exactly 8 fully separate complete figures, 4 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 4096×512, 512×512 per frame, grounded hoof line y=480.
```

### 4. 睡觉 → `sleep.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Lies down on its belly with its muzzle resting on front ankles, soft folded hooves and both eyes closed. Four subtle breathing phases: neutral, tiny inhale, peak, exhale. Ears relaxed. No sleeping symbols, no floor.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

## 闲时动作

### 5. 东张西望 → `look_around.png`（6 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front on. Stay front-seated. 1 look center, 2 eyes lead gaze left, 3 tilt head left and lift left ear slightly, 4 eyes lead gaze right, 5 tilt head right and lift right ear slightly, 6 center. Keep feet in place.

One real transparent animation contact sheet, exactly 6 fully separate complete figures, 3 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 3072×512, 512×512 per frame, grounded hoof line y=480.
```

### 6. 洗脸 → `groom.png`（6 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front three-quarter. Sit comfortably at front three-quarter angle. 1 rest, 2 lift one short foreleg, 3 tip muzzle down to the same forehoof, 4 brush the side of its cheek gently with the same forehoof, 5 lower it halfway, 6 plant it back onto ground. The other forehoof stays planted; no fingers or hands.

One real transparent animation contact sheet, exactly 6 fully separate complete figures, 3 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 3072×512, 512×512 per frame, grounded hoof line y=480.
```

### 7. 伸懒腰 → `stretch.png`（6 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Four-footed right profile. 1 neutral stand, 2 slide both forehooves ahead, 3 bend forelegs and lower chest, 4 deepest stretch with rear raised, 5 draw hooves back, 6 neutral. Keep the fleece higher on the rump in the deepest stretch.

One real transparent animation contact sheet, exactly 6 fully separate complete figures, 3 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 3072×512, 512×512 per frame, grounded hoof line y=480.
```

### 8. 打哈欠 → `yawn.png`（5 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front on. Settle seated; lower eyelids and part mouth; small oval yawn; close mouth and eyes; reopen into neutral. Keep mouth subtle and head intact.

One real transparent animation contact sheet, exactly 5 fully separate complete figures, 3 columns and 2 rows, reading left to right, top to bottom. Leave bottom-right cell empty. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2560×512, 512×512 per frame, grounded hoof line y=480.
```

### 9. 撒娇 → `love.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front on. Seated look up; lean head left with softened eyes; lean right with small woolly tail curling gently; settle. No hearts, the program draws effects.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

## 互动和表情

### 10. 开心 → `happy.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front on. 1 seated ears perk, 2 lift gently in a small hop with both front hooves tucked, 3 at apex smile with eyes closed and tail flicking, 4 return to the exact usual seated pose.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

### 11. 好奇 → `curious.png`（3 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front on. Seated look forward; move pupils a little to one side and perk ears; gently tilt head toward interest. No question mark.

One real transparent animation contact sheet, exactly 3 fully separate complete figures, 3 columns and 1 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 1536×512, 512×512 per frame, grounded hoof line y=480.
```

### 12. 惊讶 → `surprised.png`（3 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front on. Sitting neutral; eyes widen with pupils shrinking a little and ears perk; tiny recoil with a small muted O mouth. No motion marks.

One real transparent animation contact sheet, exactly 3 fully separate complete figures, 3 columns and 1 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 1536×512, 512×512 per frame, grounded hoof line y=480.
```

### 13. 打招呼 → `wave.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front on. Sit and lift the same near forehoof once; wave it outward; wave it inward; lower it. Keep the other hoof grounded.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

### 14. 敲门 → `knock.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. 1 four-foot stand; 2 lift just the near forehoof; 3 reach the same cloven forehoof horizontally to the right and tap an invisible door; 4 retract it. Clearly keep three other hooves bearing the lamb's weight in the raised poses. No door.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

## 物理动作

### 15. 跳跃 → `jump.png`（5 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. 1 gather into crouch; 2 rise and reach both forehooves forward; 3 descending and leaning forward with forehooves lower; 4 touch down on forehooves; 5 stable neutral stance. Keep the same head size throughout.

One real transparent animation contact sheet, exactly 5 fully separate complete figures, 3 columns and 2 rows, reading left to right, top to bottom. Leave bottom-right cell empty. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2560×512, 512×512 per frame, grounded hoof line y=480.
```

### 16. 下落 → `fall.png`（2 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Unsupported descent with body compact and hooves below; reach forehooves down a little further with hind hooves following. No ground contact or effects.

One real transparent animation contact sheet, exactly 2 fully separate complete figures, 2 columns and 1 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 1024×512, 512×512 per frame, grounded hoof line y=480.
```

### 17. 落地 → `land.png`（3 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Forehooves touch down; legs bend and chest lowers to absorb impact; return to stable standing with tail settling.

One real transparent animation contact sheet, exactly 3 fully separate complete figures, 3 columns and 1 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 1536×512, 512×512 per frame, grounded hoof line y=480.
```

### 18. 被拎起 → `dangle.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front on. Front view. Held by invisible support behind the nape. Steady upright head, very compact body, two short forelegs bent in front of chest and two short hind legs dangling below the rump with visible air around the legs. 1 neutral, 2 slight sway left, 3 center, 4 slight sway right. No hand, no sitting or touching ground.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

## 过渡动作

### 19. 坐下 → `sit_down.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Start in neutral standing; bend the hind legs; hips lower and tail follows; finish seated with both front hooves planted.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

### 20. 起身 → `stand_up.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Start seated; lean weight forward onto forehooves; lift hips and straighten rear legs; end in the neutral standing profile used by the walk.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

### 21. 被撸 → `petted.png`（6 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front on. Sit neutral; ears lower slightly; blink; contented half-lidded eyes; relax shoulders; return seated neutral. No hands or effects.

One real transparent animation contact sheet, exactly 6 fully separate complete figures, 3 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 3072×512, 512×512 per frame, grounded hoof line y=480.
```

## 穿梭、便签和传文件

### 22. 叼包裹走路 → `walk_parcel.png`（8 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. A single small plain kraft parcel carried by a short loop held gently in its mouth. Same eight four-beat lamb walk poses: near forehoof contact, transfer, hind hoof passes, far forehoof reaches, far contact, opposite transfer, near hind hoof passes, near forehoof reaches. Keep all hooves attached and visible when anatomically appropriate.

One real transparent animation contact sheet, exactly 8 fully separate complete figures, 4 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 4096×512, 512×512 per frame, grounded hoof line y=480.
```

### 23. 探头 → `peek.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Stay low on all fours; lean forward; extend head and nose to the right with eye visible; hold the peeking pose. No wall or cover.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

### 24. 贴便签 → `stick_note.png`（5 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. 1 right profile, one small blank pale note in its mouth; 2 pass it to the inner side of one cloven forehoof; 3 reach toward an invisible vertical surface with that same forehoof; 4 press the note flat with the same hoof; 5 retract the hoof, leaving the note hanging briefly where it was placed. No wall, writing, or additional objects.

One real transparent animation contact sheet, exactly 5 fully separate complete figures, 3 columns and 2 rows, reading left to right, top to bottom. Leave bottom-right cell empty. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2560×512, 512×512 per frame, grounded hoof line y=480.
```

### 25. 委屈 → `sad.png`（3 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front on. Sit still; gaze down and tilt ears outward slightly; hold with low tail and a small downturned mouth. No tears or effects.

One real transparent animation contact sheet, exactly 3 fully separate complete figures, 3 columns and 1 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 1536×512, 512×512 per frame, grounded hoof line y=480.
```

## 闲时玩耍

### 26. 打滚 → `roll.png`（6 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: front three-quarter. Front three-quarter sequence. 1 drop shoulder; 2 lie gently on one flank; 3 roll on back with four short cloven hooves tucked up; 4 continue toward the opposite flank; 5 tuck legs beneath fluffy body; 6 finish on belly. Keep the single short tail attached and count limbs consistently.

One real transparent animation contact sheet, exactly 6 fully separate complete figures, 3 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 3072×512, 512×512 per frame, grounded hoof line y=480.
```

### 27. 扑 → `pounce.png`（6 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Crouch low and fix gaze; shift weight back; spring forward; stretch both forehooves quietly toward an invisible target; forehooves make contact; settle low. Keep the body pivot stable and no target.

One real transparent animation contact sheet, exactly 6 fully separate complete figures, 3 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 3072×512, 512×512 per frame, grounded hoof line y=480.
```

## 宠物之间的互动

### 28. 蹭蹭 → `nuzzle.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. 1 stand in close approach, 2 gently extend head forward, 3 extend nose a little farther right with nose tip clearly visible, 4 return to the start. A short tender rubbing motion, body stationary. No props or partner.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

### 29. 邀玩 → `play_bow.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Stand alert; slide forehooves forward; bow with chest low and rump up; hold a playful bow, small woolly tail lifting a little. Rump remains above chest.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

### 30. 快跑 → `run.png`（6 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Gather with all hooves close; push off from hind hooves; stretch forward suspended; near front contact; hind hooves swing underneath; gather for seamless loop. Natural lamb gallop.

One real transparent animation contact sheet, exactly 6 fully separate complete figures, 3 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 3072×512, 512×512 per frame, grounded hoof line y=480.
```

### 31. 击掌 → `high_five.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. 1 four-foot stand; 2 lift just the visible near forehoof; 3 bring it forward slightly above the shoulder; 4 hold the raised forehoof forward with its warm brown cloven pad visibly facing the viewer, contact center distinct. No other character. Exactly four attached limbs.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

## 窗口花园

### 32. 浇花 → `water.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. Seated securely on both hindquarters, both short front limbs cradle one small round matte teal #5FA8A0 watering can from both sides in front of body, with one loop top handle and long thin spout pointing right. 1 lift; 2 tip forward; 3 spout angles 35 degrees down-right; 4 hold angle with a content blink. The spout tip is clear in frame 4. No water, plants or drips.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

### 33. 收获 → `harvest.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. 1 stand on four hooves and look up-right; 2 rise onto hind legs and reach one forehoof up-right; 3 pull the same hoof down to the chest; 4 sit securely on the rump, both forehooves together against the chest, eyes happily closed. Leave the space between the hooves empty. No object or plant.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```

### 34. 嗅一嗅 → `sniff.png`（4 帧）

```text
Use case: stylized-concept. The attached approved model sheet is the exact character identity. Draw Mianjuan, the same compact young lamb with muted cream wide-lobed fleece #F4EDDD, central little forehead curl, distinct smooth oat-beige face and legs #C7A589, long softly drooping ears with dusty-rose interiors, two small brown oval dot eyes, little sheep nose, very short woolly tail, warm rounded mushroom-brown outlines #584039, simple dim shade and no clothing or horns. Always preserve four short articulated limbs with small dark cloven hoof tips, don't draw fingers or extra limbs. Head and markings stay the same across frames. Face and fleece stay warm and opaque.

View: right profile. 1 lower the muzzle a little; 2 bring the muzzle down near invisible floor, eyes half closed; 3 nose near the floor and rump still up; 4 raise head, perk ears slightly and lift one forehoof at the discovery. No ground, hole, seed, graphic marks, or effects.

One real transparent animation contact sheet, exactly 4 fully separate complete figures, 2 columns and 2 rows, reading left to right, top to bottom. Wide transparent gutters. All ears, hooves, body and single tail visible, stable consistent head size, distinguish supported and moving hooves. No grid, ground, shadow, effects, text, clothing, or extra objects. Final exported strip is 2048×512, 512×512 per frame, grounded hoof line y=480.
```
