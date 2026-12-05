# 虎子生图提示词

虎子是只爱装酷的小白虎，采用附件的 Q 版日系卡通造型。标志是小「王」字额纹、蓝灰眼神、一颗小虎牙、砖红三角领巾和环纹粗尾。

## 使用方法

1. 先用第 0 条生成 `reference.png`。生成动作时，附上确认过的小「王」字版本设定图。
2. 每次复制一个动作代码块。生图按多列或多行排布，导出时从左到右、从上到下分帧，组合成透明横向长条。每帧 512×512，侧面朝右，踩地的脚底线为 y=480。
3. 组装时分别用正面与侧面头部校准尺寸，保留蹲伏和起跳的高度差。正面注意额纹保持三横一竖、约占脸宽四分之一，抬爪动作注意每只爪只有一个位置。

## 0. 角色设定图 → `reference.png`

```text
Use case: identity-preserve. Produce a clean transparent production turnaround design sheet for HUZI, the user's ORIGINAL white tiger cub in the attached character model. The attachment is the authoritative character artwork and appearance. Retain its actual character, markings, grumpy expression, broad cheeks and accessories extremely faithfully; remove the printed text and cream page ground. Use the original flat warm Q-style cartoon and softly rounded dark espresso outlines, with strong thumbnail readability. Warm creamy ivory white coat, exactly two visible short black charcoal tiger stripes on each cheek in front, one small centered charcoal 王-shaped forehead fur marking, about one quarter of the full front face width including cheeks, with three distinct horizontal bars joined by one central vertical stroke, middle bar projecting clearly to both sides and with an ivory gap on either side of the connector above and below it; this forehead pattern overrides the two-bar pattern in the original attachment, and shows three partial bands in side profile, two large charcoal body stripes on the visible side, rounded charcoal ear backs each with one small ivory spot, light warm peach ear centers, a dark-banded tail with a charcoal tip, low slate blue-gray eyes with round dark pupils, low tilted thick eyebrows with a determined frown, dusty peach nose, one very small ivory fang peeking down in front view. Full cheeks have two outward fur tufts per side. Short feline limbs, round broad paws with small toe seams; anatomically exactly four paws and no duplicate outlines of limbs. Brick red triangular neckerchief with asymmetrical visible knot and short ends as in the supplied reference, warm dark outline around its shape. Preserve individual details, head-to-body ratio and stance of the original rather than smoothing all expression away. Colors sampled in spirit from the attachment: warm ivory #F5E9D8, dark brown-black #352D2A, slate blue gray #7F96AE, muted peach nose #C9796D, brick red #A85550. Matte flat shading with one subtle warm shade at most, ample dark outline around ivory. At the size of the whole upper seated character, outer stroke about 3.3–3.7 percent of its height to read at 150 px. No texture.
Layout two rows, three columns spaced widely with transparent gaps, no panel lines. Upper row: the same FRONT SIT pose as the user sheet, complete STRICT RIGHT-FACING SIDE STAND quadruped as the reference, then complete matching REAR view with tail and little cream ear spots. Regenerate all three drawings at consistently scaled head and body size, all paws fit and front ground line aligned. Match the attachment’s original shape, collar and stripes in every view. Bottom row three separately spaced smaller head-and-neck expression studies, full ears and red scarf visible: (1) frowning and pretending to be tough, with a single tiny fang; (2) startled wide blue-gray eyes, eyebrows slightly lifted and mouth a small O; (3) trying to hide a good-natured one-sided smile, eyes softened. The bottom expressions must be immediately distinguishable. Real transparent alpha around all drawings, no big title, no text, labels, paper, floor, extra objects, cast shadow, grid, borders, gleam effects, studio backdrop, blur or watermark.
```

---

## 第一批 · 必需动作

### 1. 坐着待机 → `idle_sit.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for idle_sit. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front seated. 1 stern eyes open, tiny single fang showing. 2 slight inhale. 3 quick blink. 4 open eyes and return. Compact paws grounded.
```

### 2. 走路 → `walk.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for walk. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 8 separate whole-body figures in an equal 4-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict RIGHT profile, full eight-frame natural quadruped walk with changing contacts and four paws only. 1 near front touchdown, 2 weight moves, 3 far front passes, 4 far front touchdown, 5 rear paws follow, 6 near front lifts, 7 near front reaches, 8 approach touchdown. Tail stays behind at left and swings gently.
```

### 3. 跳跃 → `jump.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for jump. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 5 separate whole-body figures in an equal 3-column by 2-row regular layout, reading order left-to-right then next row. The sixth bottom-right cell stays blank. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile. 1 low crouch, 2 launch diagonally right and up, head remains large and torso compact, 3 descend forepaws leading, 4 forepaws touch, 5 all four planted. Don't make pose two vertical or stretch the torso.
```

### 4. 下落 → `fall.png`（2 帧）

最终条图为 1024×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for fall. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 2 separate whole-body figures in an equal 2-column by 1-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile, two airborne figures. 1 spread forepaws right and down, back paws tucked. 2 bend hind legs and point forepaws lower. Tail swings behind.
```

### 5. 落地 → `land.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for land. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 3 separate whole-body figures in an equal 3-column by 1-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile. 1 front paws make contact, 2 all limbs flex to absorb impact, 3 stable standing. Keep scale unchanged and tail fully visible.
```

### 6. 被拎起 → `dangle.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for dangle. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front view with invisible support at nape. Body stays compact and HEAD LARGE, four short limbs dangling; pose 1 neutral, 2 slight sway left below fixed head, 3 passes through center, 4 slight sway right. No hand or support drawn. PRODUCTION OVERRIDE: draw its tiny body bunched a little like a young tiger cub and leave the large wide head in front perspective exactly the same relative size as the seated model. Whole ears-to-feet height almost the same as seated height. Forearms and legs relaxed but very SHORT, bending a little, two forepaws around upper belly and two rear paws right below the mid belly; don't elongate body or make small head. Only legs below nape rock subtly. Keep scarf short, tail to one side. Forehead 王 is extra small as reference, three bars and one connecting stem clear.
```

### 7. 敲门 → `knock.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for knock. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile. 1 raise the near forepaw; 2 extend the SAME paw right to knock, 3 retract halfway, 4 pull back. Keep exactly three supporting paws while the fourth taps. No invisible hand rendered, no door or effects.
```

### 8. 开心 → `happy.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for happy. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front view. 1 crouch with mouth beginning tiny ROAR, 2 lift in a small hop with both forepaws near chest, 3 smile with tiny fang at apex, 4 soft seated landing. Only two forepaws and two hind feet, never draw duplicates on floor.
```

---

## 第二批 · 推荐动作

### 9. 坐下 → `sit_down.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for sit_down. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile. 1 neutral four-paw standing, 2 fold hind legs keeping forepaws down, 3 lower rump, 4 seated. Head and body geometry identical throughout.
```

### 10. 起身 → `stand_up.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for stand_up. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile. 1 sitting, 2 lean forward and plant forepaws, 3 raise the rear, 4 standing on all fours. Keep consistent head size.
```

### 11. 睡觉 → `sleep.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for sleep. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile with nose pointed right, eyes closed and tiger curled compactly. Paws tucked under muzzle, banded tail curled alongside, red scarf still visible. Four tiny breath increments only, resting height stays alike. No bed or sleep symbols.
```

### 12. 打哈欠 → `yawn.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for yawn. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 5 separate whole-body figures in an equal 3-column by 2-row regular layout, reading order left-to-right then next row. The sixth bottom-right cell stays blank. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front seated. 1 half-lidded, 2 opens mouth a little, 3 yawns widest with eyes closed and maybe one fang, 4 closes mouth, 5 pretends cool again. Both forepaws stay down, same plum cheeks and head size.
```

### 13. 洗脸 → `groom.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for groom. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 6 separate whole-body figures in an equal 3-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front view, SAME cub sitting on rump in an upright sitting position. At floor level ONLY TWO hind feet, one on each outer edge of a broad plain ivory belly, no grounded forepaws at center when lifted. Exactly two arms attached at shoulders, exactly two hind feet. 1 both forepaws lift, 2 same forepaws rub muzzle, 3 rub the cheeks outward, 4 both back toward muzzle, 5 one wipes ear and the other rests toward chest, 6 lower both onto upper thighs. Keep both back feet isolated. Never superimpose lifted arms on top of the reference's lowered forelegs. NO extra paws or anatomical ghosts.
```

### 14. 伸懒腰 → `stretch.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for stretch. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 6 separate whole-body figures in an equal 3-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile. 1 relaxed four-paw stand, 2 forepaws reach, 3 chest down, 4 deepest stretch with rear raised, 5 rise, 6 all four relax. Remain a short-bodied big-headed tiger.
```

### 15. 东张西望 → `look_around.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for look_around. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 6 separate whole-body figures in an equal 3-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front view with seated torso fixed and both eyes visible. 1 look ahead, 2 glance screen-left, 3 head turns a little left, 4 center, 5 glance right, 6 head turns a little right.
```

### 16. 撒娇 → `love.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for love. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front seated. 1 pretends cool, 2 joins forepaws at chest, 3 holds those same paws near one cheek and smiles shyly, 4 lets paws lower, single tiny fang. Only two hind feet ground him while the front paws are high. No hearts.
```

### 17. 被摸头 → `petted.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for petted. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 6 separate whole-body figures in an equal 3-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front seated. 1 suspicion under lowered brows, 2 head tilts a little, 3 eyes shut and a little smile, 4 relax, 5 recenter, 6 open eyes halfway. Forepaws and two hind feet stay placed. No external hand.
```

### 18. 探头 → `peek.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for peek. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile. 1 low head crouch, 2 poke forward, 3 reach right nose furthest ahead and eyes attentive, 4 slightly draw back. Full figure including tail.
```

### 19. 贴便签 → `stick_note.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. Five-frame strictly side-on sticker animation sheet of the exact chibi white tiger HUZI from the supplied character model. Use right-facing profile in all cels, with exactly one visible eye and nose pointing directly right (true 90 degree side silhouette, not 3/4 or front). Keep his cream fur, two cheek stripes, small 王 forehead mark read as three short bands in profile, striped tail behind left, blue-gray visible eye, dark round ear and muted brick-red knotted scarf. Same head diameter throughout. Use a short squat torso and bent rear legs while he works, avoid becoming much taller. His only two front paws hold one small square pale-yellow blank paper note. 1 squat on hindquarters, both paws hold note at chest, nose faces right. 2 raise note slightly and keep facing right. 3 extend forward horizontally to right with both paws as if pressing paper against invisible wall, no wall drawn. 4 tap with near paw while far one begins lowering, note still visible. 5 relax into a strict side-view seated stance and lower both paws, paper now absent. All five figures must look right with ONE visible eye only; no duplicated forepaws at feet. Tiny tiger has exactly four paws total. Bold smooth warm-dark ink and opaque matte colors. True transparent background and generous gaps. Exactly five isolated fully visible figures in a 3 columns, 2 rows grid, 3 top and 2 bottom, bottom-right unused blank. No scene, shadow, other props, text, labels, or grid lines.
```

### 20. 叼纸条走路 → `walk_note.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for walk_note. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 8 separate whole-body figures in an equal 4-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Right facing strict profile, holding one small blank pale yellow note carefully in mouth. Eight successive quadruped steps with exact four legs: near forefoot touches, shift, far forefoot passes, far forefoot extends, opposite contact, shift, near passes, near extends. Note always gripped at corner, one note only. Do not obscure eyes or red scarf.
```

### 21. 叼包裹走路 → `walk_parcel.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for walk_parcel. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 8 separate whole-body figures in an equal 4-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Right facing strict profile. Hold a small plain kraft parcel by a short carrying loop in mouth while taking eight successive quadruped steps: near forefoot touch, shift, far forefoot passes, far forefoot extends, opposite contact, shift, near passes, near extends. Box carried high enough to stay above paws, tiny and unlabelled. Same head and body proportions as walk.
```

### 22. 打招呼 → `wave.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for wave. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front seated. Only one forepaw lifts out to the left at shoulder height, and the other forepaw relaxes above its rear foot. 1 lift, 2 rock paw outward, 3 curl in, 4 halfway return. Four paws total, no duplicate lowered version of the waving paw.
```

### 23. 好奇 → `curious.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for curious. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 3 separate whole-body figures in an equal 3-column by 1-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front seated. 1 looks straight, 2 one brow lifts, 3 head tilts a little and both eyes open wider. Same body, four paws and same stripe geometry, no symbols.
```

### 24. 惊讶 → `surprised.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for surprised. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 3 separate whole-body figures in an equal 3-column by 1-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front view. 1 stern sitting, 2 sees something and bounces a little, eyes round and both forepaws lift, 3 sits with eyes wide and O-shaped mouth. Only two front paws and two distinct grounded back paws in sitting poses.
```

---

## 第三批 · 可选动作

### 25. 委屈 → `sad.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for sad. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 3 separate whole-body figures in an equal 3-column by 1-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Front sitting. 1 frown softens, 2 look down, 3 crouch and mouth turns down. Both forepaws low. No tear graphics.
```

### 26. 打滚 → `roll.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for roll. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 6 separate whole-body figures in an equal 3-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Usually right-facing side view. 1 body low, 2 roll over side, 3 belly up with two forepaws and two hind paws visible, 4 over other side, 5 belly down, 6 seated facing right. Tail wraps through motion, no anatomy duplicates.
```

### 27. 扑 → `pounce.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for pounce. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 6 separate whole-body figures in an equal 3-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile, compact tiger makes a SHORT PLAYFUL HOP with large head, head at least 52% of whole silhouette width in all shots. 1 shoulders low, 2 rear coils, 3 rear push, 4 compact four-paw airborne pose with limbs tucked, 5 forepaws angle down, 6 land. Don't over-stretch his body or make tiny head. No other creature or effects.
```

---

## 第四批 · 宠物互动

### 28. 蹭蹭 → `nuzzle.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for nuzzle. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile, 1 normal, 2 leans muzzle forward, 3 the dusty-peach NOSE is unmistakably the rightmost feature of whole silhouette while eyes gently close, 4 draw head back. Keep tip unobstructed, paws below, keep face and body proportions identical.
```

### 29. 邀玩 → `play_bow.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for play_bow. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile. 1 extend near and far forepaws forward, 2 lower chest with rump raised, 3 lift chest a little with happy eyes, 4 return halfway to low bow. Tail swings behind with same bands.
```

### 30. 快跑 → `run.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for run. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 6 separate whole-body figures in an equal 3-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right profile six-frame compact gallop. 1 rear legs gather, 2 push and forepaws reach, 3 fully airborne with long stride but keep large head and compact trunk, 4 forepaws contact, 5 rear legs pass under, 6 rear paws contact. No speed marks across scarf or tail.
```

### 31. 击掌 → `high_five.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Create the exact same original white tiger cub Huzi (虎子) from the attached approved model as an animation contact sheet for high_five. Exact identity invariants: cream ivory coat, two dark cheek stripes on each side, blue-gray eyes and low brows, one tiny ivory fang in stern front pose, rounded dark ears with ivory rear spots, dark banded thick tail, and one dusty brick-red triangular neckerchief with short knot and tails. IMPORTANT approved tiger forehead fur pattern is a SMALL 王 mark only QUARTER of face width: three distinct rounded horizontal bars connected by a short central dark vertical; the middle bar projects to both sides; never two or four bars. At strict side angle the same mark projects as three partial bands. Keep it proportionally SMALL and clear, not a printed character or caption. Soft bold rounded warm dark outlines, opaque matte flat colors with very subtle local shading. Exactly 4 separate whole-body figures in an equal 2-column by 2-row regular layout, reading order left-to-right then next row. Wide fully transparent gutters, include paws, tail, ears and scarf completely in each pose, exactly two forepaws and two hind feet. Same large head size across frames and consistent view. No drawn grid, scene, shadows, extra limbs, other creatures, props except those explicitly requested, text or motion effects. True transparent background. Strict right 90-degree profile, keep a low seated rump with both rear feet stable, same overall height and skull diameter. 1 neutral all fours, 2 sits up with two forepaws lifted, 3 raises ONLY its near front paw to face height, 4 that near paw reaches forward and up past the nose with coral pink oval PAD clearly exposed. Far paw at chest, two grounded rear paws only. No human hand, effect or other character.
```

---

## 成图后的接触点

- `nuzzle.png` 第 3 帧取右向的鼻尖 `[473, 265]`。
- `high_five.png` 第 4 帧取举起的前爪爪垫中央 `[398, 275]`。
- `idle_sit.png` 第 3 帧取画面右侧脸颊 `[383, 266]`、左侧脸颊 `[106, 266]`。
- `dangle.png` 后颈抓点取 y=291，侧面站姿去掉尾巴后的身体半宽取 166 像素。

```powershell
lanpet.exe --check-pet .\huzi --render-sheet .\huzi-check.png
```
