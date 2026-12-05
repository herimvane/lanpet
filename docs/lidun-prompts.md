# 栗墩生图提示词（可直接复制）

栗墩（`lidun`）是只安静认真的小棕熊。栗棕身体、饼干色口鼻、小圆耳、小豆眼和宽熊掌。敲门时会先把重心挪稳，再伸出前爪。

## 使用方法

1. 每次复制一个完整代码块，并附上 [已确认的角色设定图](../sprites/lidun/reference.png)。
2. 按从左到右、从上到下切分为透明横条。每帧 512×512，着地脚底线 y=480，侧面朝右。
3. 以约 370 像素的坐姿作尺度基准。保持同组帧头部大小一致，保留俯身、腾空和落地时的高度变化。
4. 蹭蹭中间帧量鼻尖，击掌末帧量爪心。浇水和收获以各自最后一帧定位壶嘴和两爪之间的位置。

## 0. 角色设定图

```text
Use case: stylized-concept. Original character model sheet for Lidun, a sleepy gentle young BROWN BEAR, for a small desktop pet sprite. Distinct bear silhouette, immediately recognizable as a brown bear cub: small round ears high at the sides, broad rounded forehead, soft blocky short rounded rectangular muzzle with a cocoa triangular bear nose, shoulders slightly higher than rump in right profile, low roughly bean-shaped body, four short sturdy legs and notably broad short blunt paws with two tiny curved divisions, and a tiny barely visible naturally short bear tail. No visible claws or fingers. Single coat warm chestnut brown #A96E4D, one clear light biscuit oval muzzle patch #E9C6A0, lighter mocha round ear interiors #C98E6D, dark warm cocoa line #54372F and small dark oval dot eyes without white or highlights. Keep chest and tummy uniformly the same single brown coat color in neutral pose. No belly bib, chest crescent, ring tail, facial mask, fangs, claws, accessories, collar, scarf, clothing, logos or badges. Restrained, warm Japanese chibi flat cartoon and round edges, confidently drawn simplified shape with matte color, at most one discrete subtle tone. It looks very kind and slightly serious, with the weight of a cub rather than a plush toy. Use sparse detail and confident rounded outlines legible on light or dark computer desktop at 150px.
Exactly nine separate drawings arranged in equal 3-column by 3-row grid with very generous invisible gutters. Whole figures and head-only studies contained wholly in their panels with substantial margin from all sheet edges, no layout labels or lines. TOP ROW full front sitting with forepaws grounded and rear paws visible at the sides, full strict right-facing side standing quadruped, and full rear sitting with two bear ears and the tiny tail. Equal full-body head scale across the top. MIDDLE ROW three isolated face expressions with complete round ears: quiet neutral dot eyes, slightly tilted curious head with one gently raised brow, and happy closed-eyes smile. BOTTOM ROW three matching full-body strict RIGHT-facing action checks, same head scale: 1 four-legged walking with modest weight on distinct paws in different phases, one forepaw extended; 2 near forepaw lifted alone to tap an invisible door, with three other legs visibly bearing weight; 3 sits firmly on its haunches and uses BOTH forepaws to support a single small round matte teal watering can #5FA8A0, can outside its chest, narrow rightward spout, circular handle, no water. The upright seated figure is still a small bear with a compact torso. Real alpha transparency and opaque clean colors inside the silhouettes. No floor, shadows, background, text, particles, brand or other objects.
```

## 基础动作

### 1. 坐着待机 → `idle_sit.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front on. Front seated with large forepaws resting apart and rear pads lightly visible on either side. 1 quiet neutral, 2 small shoulder rise with inhale, 3 brief blink, 4 settle. Same weight and equal head size throughout.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 2. 走路 → `walk.png`（8 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. A compact young bear's grounded walk, deliberate and slightly heavy. Eight different paw phases: 1 near forepaw contact; 2 weight transfers; 3 far hind paw passes; 4 far forepaw reaches; 5 far forepaw contact; 6 opposite transfer; 7 near hind paw passes; 8 near forepaw reaches. Keep shoulder hump subtle and body pivot steady, face the same way. Same head scale as seated.

Exactly 8 separate whole-body drawings arranged in 4 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 4096×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 3. 叼纸条走路 → `walk_note.png`（8 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. A compact deliberate young bear walk with one small folded pale note held by its muzzle below the eyes. Eight distinct gait phases with alternate near and far paw contact, weight transfer, swing, and reach. Keep the paper attached to the mouth the entire time. Blank note and no additional object.

Exactly 8 separate whole-body drawings arranged in 4 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 4096×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 4. 睡觉 → `sleep.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Eyes shut, body curled comfortably on the ground, head rests directly on its front paws, nose low. Four subtly varied breathing positions with the same anchored head, neutral, tiny inhale, peak, exhale. No bed, sleeping symbols, or floor.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

## 闲时动作

### 5. 东张西望 → `look_around.png`（6 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front on. Eyes and head face forward; pupils glance left; head gently follows left; pupils move right first; head gently follows right; settle forward. Keep body seated.

Exactly 6 separate whole-body drawings arranged in 3 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 3072×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 6. 洗脸 → `groom.png`（6 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front three-quarter. Sit still; lift one front paw; lick the same paw with tiny subdued tongue; touch it to cheek; stroke down once; lower the same paw.

Exactly 6 separate whole-body drawings arranged in 3 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 3072×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 7. 伸懒腰 → `stretch.png`（6 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Stand neutrally; slide forepaws forward; lower chest; deepest stretch with hips high; pull forepaws back; stand neutrally. Keep both forepaws on floor during the stretch.

Exactly 6 separate whole-body drawings arranged in 3 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 3072×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 8. 打哈欠 → `yawn.png`（5 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front on. Settle seated; lower eyelids and part mouth; small oval yawn; close mouth and eyes; reopen into neutral. Keep mouth subtle and head intact.

Exactly 5 separate whole-body drawings arranged in 3 columns by 2 rows, left to right, top to bottom. Keep the final empty cell entirely blank. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2560×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 9. 撒娇 → `love.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front on. Seated look up; lean head left with softened eyes; lean right with rear shifting gently; settle. No hearts, the program draws effects.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

## 互动和表情

### 10. 开心 → `happy.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front on. 1 seated ears perk, 2 lift gently in a small hop with both front paws tucked, 3 at apex smile with eyes closed and tail flicking, 4 return to the exact usual seated pose.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 11. 好奇 → `curious.png`（3 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front on. Seated look forward; move pupils a little to one side and perk ears; gently tilt head toward interest. No question mark.

Exactly 3 separate whole-body drawings arranged in 3 columns by 1 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 1536×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 12. 惊讶 → `surprised.png`（3 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front on. Sitting neutral; eyes widen with pupils shrinking a little and ears perk; tiny recoil with a small muted O mouth. No motion marks.

Exactly 3 separate whole-body drawings arranged in 3 columns by 1 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 1536×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 13. 打招呼 → `wave.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front on. Sit and lift the same near forepaw once; wave it outward; wave it inward; lower it. Keep the other paw grounded.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 14. 敲门 → `knock.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. One forepaw only. 1 neutral standing, 2 shift weight onto the other three grounded paws and lift near forepaw, 3 extend that same paw to tap an invisible door, 4 withdraw. Keep wide short paw visible and show three planted supports in raised frames. No door.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

## 物理动作

### 15. 跳跃 → `jump.png`（5 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. 1 gather into crouch; 2 rise and reach both forepaws forward; 3 descending and leaning forward with forepaws lower; 4 touch down on forepaws; 5 stable neutral stance. Keep the same head size throughout.

Exactly 5 separate whole-body drawings arranged in 3 columns by 2 rows, left to right, top to bottom. Keep the final empty cell entirely blank. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2560×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 16. 下落 → `fall.png`（2 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Unsupported descent with body compact and paws below; reach forepaws down a little further with hind paws following. No ground contact or effects.

Exactly 2 separate whole-body drawings arranged in 2 columns by 1 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 1024×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 17. 落地 → `land.png`（3 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Forepaws touch down; legs bend and chest lowers to absorb impact; return to stable standing with tail settling.

Exactly 3 separate whole-body drawings arranged in 3 columns by 1 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 1536×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 18. 被拎起 → `dangle.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front on. Front view, supported invisibly at the nape; head steady; compact belly with both forepaws curled inward and both short hind paws clearly dangling below the rump. 1 centered, 2 tiny swing left under steady head, 3 centered, 4 swing right. No grabbing hand or support shown; no sitting pose; nothing touches a floor.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

## 过渡动作

### 19. 坐下 → `sit_down.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Start in neutral standing; bend the hind legs; hips lower and tail follows; finish seated with both front paws planted.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 20. 起身 → `stand_up.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Start seated; lean weight forward onto forepaws; lift hips and straighten rear legs; end in the neutral standing profile used by the walk.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 21. 被撸 → `petted.png`（6 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front on. Sit neutral; ears lower slightly; blink; contented half-lidded eyes; relax shoulders; return seated neutral. No hands or effects.

Exactly 6 separate whole-body drawings arranged in 3 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 3072×512, one 512×512 frame per pose, grounded paw line y=480.
```

## 穿梭、便签和传文件

### 22. 叼包裹走路 → `walk_parcel.png`（8 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Strict right-facing grounded four-pawed bear walk with one tiny pale kraft parcel held by a short loop at the mouth throughout. Eight distinct walk phases with alternate near and far paw contact, weight transfer, swing, and reach. The compact parcel remains next to the muzzle and never blocks the eye. No label, no writing.

Exactly 8 separate whole-body drawings arranged in 4 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 4096×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 23. 探头 → `peek.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Stay low on all fours; lean forward; extend head and nose to the right with eye visible; hold the peeking pose. No wall or cover.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 24. 贴便签 → `stick_note.png`（5 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Hold a small blank pale sticky note in mouth; transfer it to one front paw; extend the note with the same paw; press it against an invisible vertical surface; pull that paw back. No wall or text.

Exactly 5 separate whole-body drawings arranged in 3 columns by 2 rows, left to right, top to bottom. Keep the final empty cell entirely blank. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2560×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 25. 委屈 → `sad.png`（3 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front on. Sit still; gaze down and tilt ears outward slightly; hold with low tail and a small downturned mouth. No tears or effects.

Exactly 3 separate whole-body drawings arranged in 3 columns by 1 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 1536×512, one 512×512 frame per pose, grounded paw line y=480.
```

## 闲时玩耍

### 26. 打滚 → `roll.png`（6 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: front three-quarter. Front three-quarter: 1 lower one shoulder, 2 sink to one flank, 3 roll belly up with all four short paws in front of body, 4 continue toward the opposite flank, 5 tuck the paws, 6 settle low with head raised. Keep short hidden tail naturally attached. No dust or motion marks.

Exactly 6 separate whole-body drawings arranged in 3 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 3072×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 27. 扑 → `pounce.png`（6 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Crouch low and fix gaze; shift weight back; spring forward; stretch both forepaws quietly toward an invisible target; forepaws make contact; settle low. Keep the body pivot stable and no target.

Exactly 6 separate whole-body drawings arranged in 3 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 3072×512, one 512×512 frame per pose, grounded paw line y=480.
```

## 宠物之间的互动

### 28. 蹭蹭 → `nuzzle.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. 1 stand in close approach, 2 gently extend head forward, 3 extend nose a little farther right with nose tip clearly visible, 4 return to the start. A short tender rubbing motion, body stationary. No props or partner.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 29. 邀玩 → `play_bow.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Stand alert; slide forepaws forward; bow with chest low and rump up; hold a playful bow, rear shifting a little. Rump remains above chest.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 30. 快跑 → `run.png`（6 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Gather with all paws close; push off from hind paws; stretch forward suspended; near front contact; hind paws swing underneath; gather for seamless loop. Natural bear gallop.

Exactly 6 separate whole-body drawings arranged in 3 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 3072×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 31. 击掌 → `high_five.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. 1 four-paw neutral, 2 raise one near forepaw, 3 extend the same paw rightward, 4 present its broad contact pad facing the viewer as an obvious high-five target. The other three paws stay grounded. No claws, fingers or partner.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

## 窗口花园

### 32. 浇花 → `water.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. Both front paws visibly support ONE small round matte teal #5FA8A0 watering can with a raised rounded handle and long narrow rightward spout. Sit on haunches with both hind paws grounded. The near forepaw supports the can body and the far forepaw is clearly visible separately holding it from the other side. 1 raise can, 2 begin tipping, 3 spout about 35 degrees down and right, 4 maintain angle with a gentle closed-eye smile. Spout tip clearly visible in frame 4. No plant or water drawn.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 33. 收获 → `harvest.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. 1 four-pawed stand peering up right, 2 balance on rear paws and reach just one forepaw up diagonally right, 3 pull the same paw back gently to chest, 4 sit grounded with both broad forepaws held together in front of chest and eyes closed in a smile. Nothing in the paws; no fruit, basket or plant.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```

### 34. 嗅一嗅 → `sniff.png`（4 帧）

```text
Use case: stylized-concept. The attached approved sheet is authoritative for this exact original brown bear cub Lidun. Round ears with light mocha interiors, warm chestnut-brown #A96E4D unmarked body from chest to rump, a pale biscuit oval muzzle #E9C6A0, short broad cocoa nose, small dark oval dot eyes, stout short limbs with wide rounded paws and a very short bear tail. Warm cocoa #54372F contour and matte flat warm colors, one subtle flat shade at most. Compact bear, not a human or plush toy, no clothing, whiskers, fangs or claws. Exactly four anatomically attached paws whenever all are visible. Preserve the exact head and body scale, coloration and shape from frame to frame.

View: right profile. 1 look down, 2 bring its broad nose near the invisible floor, eyes half closed, 3 lower nose close to the floor with a little shoulder shift, 4 perk up, lift one forepaw slightly, look down with visible open eye. No seed, earth, punctuation or effects.

Exactly 4 separate whole-body drawings arranged in 2 columns by 2 rows, left to right, top to bottom. Very wide gutters and empty margins. Every drawing is whole and every paw and ear fits naturally. Transparent contact sheet with genuine alpha and opaque colors inside the figure. No checkerboard, background, ground, shadow, text, effects, cell boundaries or extra objects. Final export 2048×512, one 512×512 frame per pose, grounded paw line y=480.
```
