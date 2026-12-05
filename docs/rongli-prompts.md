# 绒栗生图提示词

绒栗是热心、偶尔忘事的小松鼠，采用 Q 版日系卡通。保持四个识别特征：卷成问号的大尾巴、栗棕尾尖、奶油色口鼻与胸口、莓紫领结。

## 使用方法

1. 用第 0 条生成 `reference.png`，之后生成每个动作时一律附上这张设定图。每次只复制一个动作提示词。
2. 生图先按提示词排成网格。导出时按从左到右、从上到下的顺序取出各帧，放进一条透明的横向 PNG。每帧 512×512，朝右的动作由 lanpet 镜像。接地脚底线为 y=480。
3. 每个标题写有帧数和文件名。重做互动帧后，按最终裁切和组装的坐标重新测 `anchors`。

## 0. 角色设定图 → `reference.png`

```text
Use case: stylized-concept. A polished CHARACTER DESIGN TURNAROUND for Rongli, an original Japanese chibi kawaii young RED SQUIRREL desktop pet. She is bright, eager, a little forgetful. Rich warm cinnamon orange-brown #BC7551 coat, creamy oat #F6E9D6 muzzle, chest and belly, chestnut #88513D only across one clean band near the broad tail tip and as a tiny accent at the ear tips. A clearly visible small low-saturation BERRY PLUM #806387 fabric BOW TIE tied at neck, with a plain darker knot and a thin strap visible from behind. No other clothes, no prop, no yellow scarf. Large gently rounded head about 55% of sitting height, softly plump cheeks, two small upright ears with short soft triangular point, round warm dark brown eyes placed low with exactly two little ivory glints per eye when open, tiny dark button nose, subtle peach cheek blush, a tiny lively mouth, short rounded paws, small body. Her single big signature bushy tail curls behind her in a QUESTION-MARK-LIKE arc: broad round taper, curves UP and then hooks TOWARD THE HEAD; a small fully transparent gap separates the inward-curling tip from the ear or head in strict profile. The tail should be unmistakable, soft and fluffy through its outline shape, no strands, no fur texture, just one or two broad scallops. Front-facing tail rises on the image RIGHT (squirrel's own LEFT); back view follows the same anatomical placement with the tail on image LEFT. In right-facing profile nose points right and large tail rises on the left without hiding the necktie. Grounded paw silhouettes separated and complete. One squirrel with the same markings and model in every view. Outline thick, round and smooth warm dark brown #563A31, around 3.1–3.7 percent of front sitting silhouette height for desktop readability, flat matte solid colors with at most one very subtle flat shade, no gradients.
The sheet is arranged in 3 columns by 2 rows, generous fully transparent gutters and no grid lines. Upper row: full FRONT SITTING view with front paws gently forward; strict SIDE VIEW FACING RIGHT on four paws showing the entire hooked tail and nose in profile; full BACK SITTING view showing the bow strap and curl of tail. Each upper pose is fully visible, feet align, head scale consistent. Lower row: 3 distinctly smaller upper-body expression studies, with ears, neck bow and cheeks fully visible. First looks ahead with a little eager smile, second looks at its own paws with wide puzzled eyes and a slight tilt, third smiles with crescent eyes. No text, paper, shadows, ground, scenery, halo, labels, props, watermark, reference grid or other character. Genuine transparency around silhouettes. Original, very readable when viewed at 150 px square.
```

---

## 第一批 · 必需动作

### 1. 坐着待机 → `idle_sit.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for idle_sit. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 4 individual full-body poses in a rigid 2-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Front view, seated, 1 calm smiling eyes open, 2 little breath up tail shifted a bit, 3 short blink tail tip curls, 4 eyes open tail returns.
```

### 2. 走路 → `walk.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for walk. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 8 individual full-body poses in a rigid 4-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict RIGHT profile, full quadrupedal walk. 1 near forepaw contact; 2 weight goes forward; 3 far forepaw passes near; 4 far forepaw contact; 5 near rear paw follows; 6 near forepaw lifts; 7 near forepaw reaches; 8 about to contact. Tail hangs in a high loose question arc on the left, bobs only lightly. Curl stays compact with clear margin around its outer tip.
```

### 3. 跳跃 → `jump.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for jump. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 5 individual full-body poses in a rigid 3-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. Leave the bottom-right sixth cell empty and transparent. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile. 1 crouch with rear paws loaded. 2 rising and reaching right-up with forepaws, body tilted up, rear legs extended. 3 descending with forepaws pointed down and tail raised. 4 forepaws touch, rear paws coming down. 5 standing on all four paws. Entire tail in every cel.
```

### 4. 下落 → `fall.png`（2 帧）

最终条图为 1024×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for fall. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 2 individual full-body poses in a rigid 2-column by 1-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile in the air. 1 body slightly nose-down, paws reaching down and apart. 2 feelers tuck rear paws a little, front paws more downward. Tail flexes up but retains curled tip.
```

### 5. 落地 → `land.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for land. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 3 individual full-body poses in a rigid 3-column by 1-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile. 1 front paws reach baseline while rear paws still up. 2 bend all legs to absorb impact and tail arcs forward briefly. 3 return to four-paw standing. Ground is implied only.
```

### 6. 被拎起 → `dangle.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for dangle. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 4 individual full-body poses in a rigid 2-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Front view. Softly held by an invisible grip at the nape. 1 body and four paws hang vertically, tail hangs down to the side with curled tip. 2 lower body sways a little screen-left. 3 through center. 4 sway to screen-right. Head stays at fixed height. No hand or hook visible.
```

### 7. 敲门 → `knock.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for knock. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 4 individual full-body poses in a rigid 2-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile. 1 raise near forepaw, other three support. 2 tap forward toward right with one front paw while other remains down, 3 pull back part way, 4 retract ready to repeat. No wall, no drawn sound effects.
```

### 8. 开心 → `happy.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for happy. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 4 individual full-body poses in a rigid 2-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Front view. 1 smile as crouching. 2 hop, paws raised chest high. 3 apex crescent eyes with delighted grin, tail bobs. 4 feet back down, soft bend at knee. Clear differing silhouettes.
```

---

## 第二批 · 推荐动作

### 9. 坐下 → `sit_down.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for sit_down. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 4 individual full-body poses in a rigid 2-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile. 1 four-paw standing, 2 fold rear legs and shift rearward, 3 lower hips with forepaws in place, 4 seated with a curled high tail and front paws close.
```

### 10. 起身 → `stand_up.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for stand_up. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 4 individual full-body poses in a rigid 2-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile. 1 seated with forepaws close, 2 chest leans forward and plants hands, 3 rear legs extend and hips lift, 4 all fours in relaxed stand.
```

### 11. 睡觉 → `sleep.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Exact same squirrel Rongli in the attached model sheet, now in a four-frame sleeping animation. Really bold dark warm brown continuous brush contour on all angles of the silhouette including the tips of the ears and around the bushy tail, slightly heavier than the reference, about 4.7 percent of the sleeping pose's height. Retain her cinnamon coat, exact cream face, one low-saturation plum purple bow tie, and broad chestnut tip markings on her long curled tail. Strict right-facing profile only. Sleep pose is compact, body curled on floor, closed eyes, nose pointing to the right, front paws under cheek, big fluffy tail curled close over its hips without covering the bow tie, complete silhouette. Four separated complete illustrations in an evenly spaced 2x2 grid, with nothing touching any neighbor. Pose order: upper left asleep relaxed, upper right slight gentle inhale, lower left top of subtle inhale, lower right gently exhales. Poses almost identical, tiny ongoing breath only. All closed eyes and same body size. Extremely clear thick contours, smooth rounded joins, chibi flat two-dimensional matte colors. Genuine transparent background, no marks, text, motion effects, ground, cast shadows, props, grid, frame border, or sound symbols.
```

### 12. 打哈欠 → `yawn.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for yawn. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 5 individual full-body poses in a rigid 3-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. Leave the bottom-right sixth cell empty and transparent. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Front sitting. 1 eyes half-lidded, 2 chin lifts and mouth opens small, 3 yawn widest eyes closed, 4 yawn closes and head lowers, 5 back to neutral. Paws stay grounded.
```

### 13. 洗脸 → `groom.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Animation anatomy correction, NOT an edit of the flawed sprite sheet. Draw the same original chibi squirrel Rongli from the attached character model for identity/colors only. Her cinnamon rust coat, cream muzzle and belly, plum-purple bow tie, rounded dark brown bold outline and big question-mark tail with a darker tip on screen right should be faithfully matched. Create exactly SIX clean full-body animation poses in a regular 3 columns × 2 rows grid, all with generous transparent margins, no cell lines. Front view with body sitting UPRIGHT IN A HUMAN-LIKE SEATED POSE, HIND-FOOT FEET AND CREAM BELLY VISIBLE. Do not trace the front legs from the model's quadruped idle pose. Each figure is a simple upright cartoon: ONE arm is attached to the lateral left shoulder and has ONE forepaw; ONE arm is attached to the lateral right shoulder and has ONE forepaw; below torso are ONLY TWO short round HIND FEET, positioned at the extreme left and right edges of the hip and pointing outward. The feet must be visibly separated by the plain continuous cream belly and broad clean negative space above, with no central toes, no extra paws, no duplicate ink forelegs, no overlapping second limb layer, and no motion trails. Treat front limb positions as replacements, not additions, with only four extremities in any frame. Six poses in reading order: (1) eyes open, two forepaws lift together in front of lower chest while two rear feet ground her. (2) both forepaws touch either side of her small muzzle, eyes closed. (3) the same two forepaws slide out over both cheeks, eyes closed, arms visibly attach to shoulders. (4) the same forepaws return to the muzzle. (5) one forepaw wipes her ear and the other remains visibly held up in front of upper chest, two hind feet only at the base. (6) both forepaws lowered and lightly resting against her own knees ABOVE the ground, rear feet are still the only extremities on the floor. Keep body and head size constant; use smooth dark brown strokes around 3–4 percent of silhouette height, flat colors, gentle proportions. Match 6 silhouettes only. True transparent background, no labels, hands entering from outside, props, floor, shadows, paper, glow, vignette, or extra limbs.
```

### 14. 伸懒腰 → `stretch.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for stretch. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 6 individual full-body poses in a rigid 3-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile. 1 stand, 2 extend forepaws forward, 3 lower chest, 4 front very low while rump high and tail arcs, 5 recover, 6 neutral standing. Keep tail shape and position consistent.
```

### 15. 东张西望 → `look_around.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for look_around. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 6 individual full-body poses in a rigid 3-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Front torso remains seated facing camera. 1 straight ahead, 2 eyes glance screen-left, 3 slight turn of head left while still showing both eyes, 4 center, 5 glance screen-right, 6 slightly turn head right. Tail always screen-right.
```

### 16. 撒娇 → `love.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for love. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 4 individual full-body poses in a rigid 2-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Front seated. 1 smile, 2 front paws together at chest and lean toward viewer, 3 touch paws to cheek and eyes lightly close, 4 recover with a tiny smile. No symbols, no hearts.
```

### 17. 被摸头 → `petted.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for petted. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 6 individual full-body poses in a rigid 3-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Front view seated, no hand. 1 half-lidded content, 2 tilt gently to one side, 3 shut eyes in smile, 4 relax lower, 5 recenter, 6 return to calm half-lidded smile. Keep paw placement and tail consistent.
```

### 18. 探头 → `peek.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for peek. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 4 individual full-body poses in a rigid 2-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile. 1 low crouch, 2 lift forequarters and poke nose right, 3 stretch head forward and widen eye, nose clearly furthest ahead, 4 slowly draw back. No cropping or landscape. Tail remains behind head to left.
```

### 19. 贴便签 → `stick_note.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for stick_note. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 5 individual full-body poses in a rigid 3-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. Leave the bottom-right sixth cell empty and transparent. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. STRICT 90 degree right profile with one eye visible and one far ear partly visible, every cel. 1 crouch with tiny pale yellow blank note held low in front paws, 2 rise onto hind limbs and raise note, 3 press it forward at shoulder height against implied surface, 4 tap paper with one forepaw to flatten, 5 lower front paws and admire placement, paper no longer visible. No actual wall, symbols or writing. Keep bow tie visible and tail completely in frame.
```

### 20. 叼纸条走路 → `walk_note.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for walk_note. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 8 individual full-body poses in a rigid 4-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile on hind paws only, hold one small pale yellow square blank sticky note in BOTH forepaws near chest. Tail behind left. Eight steps: 1 near foot planted ahead; 2 weight forward; 3 far foot swings; 4 far foot extends ahead; 5 far foot planted; 6 weight forward; 7 near foot swings; 8 near foot extends. In pose 5 the eye glances at the tail behind without changing right-facing anatomy; by pose 7 it glances down at the note. Note stays in paws and never touches another panel.
```

### 21. 叼包裹走路 → `walk_parcel.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for walk_parcel. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 8 individual full-body poses in a rigid 4-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile, strut on hind feet holding one tiny blank tan paper parcel close to chest with BOTH forepaws and the fluffy curled tail behind left. 1 near foot planted ahead, 2 weight forward, 3 far foot passing, 4 far foot extends, 5 far foot contacts ahead, 6 weight forward, 7 near foot passes, 8 near foot extends. Parcel stays held in all poses. No text or additional props.
```

### 22. 打招呼 → `wave.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for wave. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 4 individual full-body poses in a rigid 2-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Front seated, 1 raise own right forepaw, on screen-left, 2 show palm and wave outward, 3 curl it back inward, 4 partly raised and returns to loop. Other paw planted. Maintain anatomical side of tail.
```

### 23. 好奇 → `curious.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for curious. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 3 individual full-body poses in a rigid 3-column by 1-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Front seated with both eyes visible. 1 neutral, 2 wider eyes tiny tilt, 3 pronounced curious tilt, very slight delayed curling of tail tip. Both forepaws down. Keep correct tail side.
```

### 24. 惊讶 → `surprised.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for surprised. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 3 individual full-body poses in a rigid 3-column by 1-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Front view. 1 calm sitting; 2 tiny jump and wide eyes, paws open near chest; 3 seated back down, paws tucked, O-shaped mouth, tail puffed higher. No floating symbols.
```

---

## 第三批 · 可选动作

### 25. 委屈 → `sad.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for sad. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 3 individual full-body poses in a rigid 3-column by 1-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Front seated. 1 smile fades, 2 head bows and eyes look down, 3 lips downturned and shoulders tuck with tail sagging to its own left. No drops or symbols.
```

### 26. 打滚 → `roll.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for roll. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 6 individual full-body poses in a rigid 3-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right-facing view with head generally at right throughout. 1 squat low, 2 rolls onto side, 3 fully on back showing belly and upturned paws, 4 rolls over the opposite side, 5 back on belly with paws under chest, 6 pushes into seated profile. Bushy tail coils alongside body and never obscures face.
```

### 27. 扑 → `pounce.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for pounce. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 6 individual full-body poses in a rigid 3-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile. 1 lay forequarters low, 2 rear legs coil, 3 push off with hind paws, 4 forward full extension in the air, 5 forepaws reach down as tail arcs, 6 front paws plant on landing. No target or effects.
```

---

## 第四批 · 宠物互动

### 28. 蹭蹭 → `nuzzle.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for nuzzle. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 4 individual full-body poses in a rigid 2-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile all four paws, 1 lean right, 2 stretch toward right, 3 hold farthest with eyes closed in smile and THE SMALL DARK NOSE TIP THE RIGHTMOST PART OF THE ENTIRE SILHOUETTE, tail and all paws entirely left of it, 4 retract. No second character, hearts, hands or effects.
```

### 29. 邀玩 → `play_bow.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for play_bow. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 4 individual full-body poses in a rigid 2-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile, 1 reach both forepaws forward; 2 forequarters down and hindquarters clearly raised; 3 tiny eager bounce and question-mark-shaped tail up behind; 4 forequarters low again. No motion streaks, paws and tail intact per frame.
```

### 30. 快跑 → `run.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Produce production desktop pet animation cels for Rongli, EXACT same original young chibi squirrel as in the attached turnaround, for run. Keep her cinnamon coat and milk-cream muzzle and chest, low brown eyes, short upright rounded-point ears, one bushy QUESTION-MARK tail with a broad chestnut tip patch (tail appears on screen-right in a front pose and behind on screen-left in right-facing profile), and clearly recognizable BERRY PLUM simple BOW TIE. Fur is flat matte shapes, may have at most one flat subtle shade. Strong continuous clean thick dark brown ink contour, a little bolder than the reference, about 3.8 to 4.4 percent of character height so it remains easy to see at a 150px desktop display. Rounded smooth outline joins. ONLY 6 individual full-body poses in a rigid 3-column by 2-row contact sheet in reading order, left to right and then next row. Equal cels, fully transparent space of at least 8 percent around each complete silhouette including tail, exactly one complete isolated squirrel in each used cel. No grid lines, lettering, shadows, colors in the backdrop, other characters or motion effects. Real transparent alpha. Props permitted only when action specifies them. Strict right profile gallop. 1 paws coil under torso, 2 push off rear paws, 3 clear airborne stretched forward, 4 forepaws contact, 5 rear paws swing forward, 6 rear paws contact with forepaws lifting. Tail trails farther behind but retains curved tip, don’t let it touch or cross neighboring figures. No speed lines.
```

### 31. 击掌 → `high_five.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Four consecutive frames of a SINGLE-PAW HIGH-FIVE animation for the same cinnamon squirrel Rongli as in the exact model reference (purple bow tie, cream face and belly, chestnut tip on her curled fluffy tail). Match original Q-style with extra bold rounded dark brown outlines. EXACT 2 by 2 grid with wide transparent gutters, reading order. Strict 90-degree RIGHT-facing profile for all four poses; only her near eye on the face is visible, tail curls behind and to image left. Body and tail entirely inside each cel. Frame 1 upper-left: naturally standing on four feet. Frame 2 upper-right: spreads hind feet for balance and rises upright onto exactly two hind feet, front paws lifted off the floor in front of chest. Frame 3 lower-left: remains UPRIGHT ON TWO hind feet, raises one foreleg forward at a steep diagonal, flexes its visible paw towards the right. Frame 4 lower-right KEYFRAME: stakes both hind feet firmly on the floor, very clearly rears tall on her two hind feet, raises her one long visible foreleg practically like a person raising a hand, visibly points toward upper right beyond the nose, raises the palm to EYE HEIGHT or higher. The lower-right high five has the open rose-colored raised palm held WHERE A VISIBLE HUMAN HAND WOULD MEET IT to her right, separated by clear space to the right of the eye and muzzle, its shape plainly readable from silhouette. Draw the oval central rose paw PAD with small pink toe pads showing outward to right/viewer. Other front paw remains against chest. Foreleg in final pose must be unmistakably raised in an extended high five, no sitting. Four clear action silhouettes: low standing, upright, arm lift, full held high-five at end. Genuine transparent background, no letters, hands of other character, ground, drop shadows, grid lines, motion lines, or sparkle.
```

---

## 成图后的接触点

- 鼻尖取 `nuzzle.png` 第 3 帧，实测为 `[469, 282]`。
- 爪心取 `high_five.png` 第 4 帧伸出的前爪爪垫中央，实测为 `[403, 229]`。
- 脸颊取 `idle_sit.png` 第 3 帧的奶油色脸颊边缘，避开尾巴。画面右侧实测为 `[310, 295]`，左侧实测为 `[94, 295]`。
- `dangle.png` 以后颈为水平中心，抓点高度取 y=281。侧面站姿去掉尾巴后的身体半宽取 145 像素。

```powershell
lanpet.exe --check-pet .\rongli --render-sheet .\rongli-check.png
```
