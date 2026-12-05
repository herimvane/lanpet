# 橘尾生图提示词（可直接复制）

橘尾（`juwei`）是一只安静好奇的小赤狐。柿子橙毛色、奶白胸口和白尾尖，小豆眼和短尖吻。设定图里的走路、敲门和捧壶小样可用于核对四肢和尾巴的位置。

## 使用方法

1. 生成动作时附上 [确认的角色设定图](../sprites/juwei/reference.png)，每次复制一个完整代码块。
2. 从左到右、从上到下切分动作小样，拼为透明横条。帧尺寸 512×512，着地脚底线 y=480，标准侧面朝右。
3. 以待机坐姿校准头部尺度。参考坐姿身高约 370 像素，走路鼻尖到尾端总宽约 340～440 像素。每个动作的全部帧使用同一缩放倍率，俯身和腾空保留应有的高度变化。
4. 在蹭蹭的中间帧量鼻尖，在击掌的末帧量爪心；浇水和收获的接触点也以各自的最后一帧为准。

## 0. 角色设定图

```text
Use case: stylized-concept. Create a professional original character model sheet for Ju-Wei / 橘尾, a quiet, curious young RED FOX desktop pet, in minimalist warm flat chibi cartoon. This is a clean production sheet, no lettering. Draw an unmistakably fox-like silhouette with a compact oval body, short clear quadruped forelegs and hind legs, gently wedge-shaped cheek and short tapered fox muzzle, upright softly rounded triangular ears, and one brush tail with a large cream tip. In front, a gently rounded broad forehead with two tiny deep-brown oval dot eyes, low on the face, and a tiny dark brown nose; no oversized eyes, white sclera, highlights, or overemphatic face. Outer fur soft persimmon-orange #D88750, warm ivory muzzle and chest bib #F6E7CF, warm ivory tail tip roughly last quarter, muted chocolate-brown lines #55382D, subdued dusty pink inner ears. The paws are simple rounded orange shapes with discreet toe separation, clean coat blocks, no scarves, clothing, collar, gloves, or decoration. Face reads soft and slightly sleepy, kind quiet curiosity, small mouth. Head including ears around 54 percent of front seated height; make the tails broad but reasonably tucked around the hindquarters so bodies and support paws remain clearly visible. Restrained rounded opaque line width and clean simple 2-D matte fills, at most a single flat shadow. Strong silhouette readable at 150 px.
Layout: nine individually spaced drawings across three columns and three rows, equal column centers with generous transparent gaps. Top row: full FRONT seated view, full strict RIGHT-facing SIDE standing quadruped, full REAR seated view. All three share apparent head size, same grounded baseline, and frame the entire ears, paws and tail. Middle row: three smaller head-only expression samples with ears entirely visible: (1) relaxed neutral dots, (2) one turned curious gaze with small head tilt, (3) gentle closed-eyed smile. Bottom row: three whole-body strict RIGHT-facing action studies at consistent head scale: (1) walking with two legs supporting the body and one near forepaw in stride, visibly four attached limbs; (2) balancing on three paws while extending exactly ONE near forepaw to the right as if to knock, with no door; (3) seated on the haunches with BOTH distinct front paws supporting a single small round matte teal #5FA8A0 watering can at chest height, the long thin spout pointing right, no falling water. The can is the only prop on the entire sheet. Preserve all colors and markings in every view. Real alpha transparency throughout, no panel lines, floor, shadow, scenery, effects, caption, or text.
```

## 基础动作

### 1. 坐着待机 → `idle_sit.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front on. Seated facing viewer with tail tucked toward its right. 1 neutral, 2 a tiny inhale and minimal tip motion, 3 soft blink, 4 rest with eyes open. Forepaws remain on same fixed baseline. Preserve both ears and the front chest pattern.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

### 2. 走路 → `walk.png`（8 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. 1 near forepaw contact, 2 lower weight bearing, 3 opposite hind passes forward, 4 far forepaw reaching, 5 far forepaw contact, 6 lower opposite weight bearing, 7 near-side passing, 8 near forepaw reaching. A natural low-amplitude red fox step, no bounce or locomotion across the illustration. White-tipped brush held behind in a gentle raised arc to avoid excessive horizontal width. Match seated head scale and preserve the approved squat torso.

One landscape transparent animation contact sheet with exactly 8 carefully distinct full-body poses, arranged in 4 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 4096×512, 512×512 per frame; grounded baseline y=480.
```

### 3. 叼纸条走路 → `walk_note.png`（8 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Use the identical eight phases as ordinary walk: near contact, settle, pass, far reach, far contact, settle, pass, near reach. A single small folded ivory note held in mouth throughout, no lettering; the note follows the head.

One landscape transparent animation contact sheet with exactly 8 carefully distinct full-body poses, arranged in 4 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 4096×512, 512×512 per frame; grounded baseline y=480.
```

### 4. 睡觉 → `sleep.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Rest curled low on its belly with tail tucked around the paws, eyes closed. Normal breathing, slight inhale, peak, slight exhale; grounded throughout.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

## 闲时动作

### 5. 东张西望 → `look_around.png`（6 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front on. Eyes and head face forward; pupils glance left; head gently follows left; pupils move right first; head gently follows right; settle forward. Keep body seated.

One landscape transparent animation contact sheet with exactly 6 carefully distinct full-body poses, arranged in 3 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 3072×512, 512×512 per frame; grounded baseline y=480.
```

### 6. 洗脸 → `groom.png`（6 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front three-quarter. Sit still; lift one front paw; lick the same paw with tiny subdued tongue; touch it to cheek; stroke down once; lower the same paw.

One landscape transparent animation contact sheet with exactly 6 carefully distinct full-body poses, arranged in 3 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 3072×512, 512×512 per frame; grounded baseline y=480.
```

### 7. 伸懒腰 → `stretch.png`（6 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Stand neutrally; slide forepaws forward; lower chest; deepest stretch with hips high; pull forepaws back; stand neutrally. Keep both forepaws on floor during the stretch.

One landscape transparent animation contact sheet with exactly 6 carefully distinct full-body poses, arranged in 3 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 3072×512, 512×512 per frame; grounded baseline y=480.
```

### 8. 打哈欠 → `yawn.png`（5 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front on. Settle seated; lower eyelids and part mouth; small oval yawn; close mouth and eyes; reopen into neutral. Keep mouth subtle and head intact.

One landscape transparent animation contact sheet with exactly 5 carefully distinct full-body poses, arranged in 3 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Leave the bottom right cell completely empty. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2560×512, 512×512 per frame; grounded baseline y=480.
```

### 9. 撒娇 → `love.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front on. Seated look up; lean head left with softened eyes; lean right with tail tip curling gently; settle. No hearts, the program draws effects.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

## 互动和表情

### 10. 开心 → `happy.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front on. 1 seated ears perk, 2 lift gently in a small hop with both front paws tucked, 3 at apex smile with eyes closed and tail flicking, 4 return to the exact usual seated pose.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

### 11. 好奇 → `curious.png`（3 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front on. Seated look forward; move pupils a little to one side and perk ears; gently tilt head toward interest. No question mark.

One landscape transparent animation contact sheet with exactly 3 carefully distinct full-body poses, arranged in 3 equal columns and 1 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 1536×512, 512×512 per frame; grounded baseline y=480.
```

### 12. 惊讶 → `surprised.png`（3 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front on. Sitting neutral; eyes widen with pupils shrinking a little and ears perk; tiny recoil with a small muted O mouth. No motion marks.

One landscape transparent animation contact sheet with exactly 3 carefully distinct full-body poses, arranged in 3 equal columns and 1 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 1536×512, 512×512 per frame; grounded baseline y=480.
```

### 13. 打招呼 → `wave.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front on. Sit and lift the same near forepaw once; wave it outward; wave it inward; lower it. Keep the other paw grounded.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

### 14. 敲门 → `knock.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. 1 normal four-paw stand, 2 raise one near forepaw forward, 3 extend the same single paw and flex its toes to knock at an invisible door, 4 retract to relaxed stand. Other three paws carry its weight. Tail behind, no door.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

## 物理动作

### 15. 跳跃 → `jump.png`（5 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. 1 gather into crouch; 2 rise and reach both forepaws forward; 3 descending and leaning forward with forepaws lower; 4 touch down on forepaws; 5 stable neutral stance. Keep the same head size throughout.

One landscape transparent animation contact sheet with exactly 5 carefully distinct full-body poses, arranged in 3 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Leave the bottom right cell completely empty. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2560×512, 512×512 per frame; grounded baseline y=480.
```

### 16. 下落 → `fall.png`（2 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Unsupported descent with body compact and paws below; reach forepaws down a little further with hind paws following. No ground contact or effects.

One landscape transparent animation contact sheet with exactly 2 carefully distinct full-body poses, arranged in 2 equal columns and 1 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 1024×512, 512×512 per frame; grounded baseline y=480.
```

### 17. 落地 → `land.png`（3 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Forepaws touch down; legs bend and chest lowers to absorb impact; return to stable standing with tail settling.

One landscape transparent animation contact sheet with exactly 3 carefully distinct full-body poses, arranged in 3 equal columns and 1 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 1536×512, 512×512 per frame; grounded baseline y=480.
```

### 18. 被拎起 → `dangle.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front on. Suspended by unseen support above the nape, the large upright head stays steady. Two short forepaws hang curled by the chest and two separate hind paws dangle below the rump. The fox is clearly in the air, not sitting or standing, tail hangs freely diagonally beside it. 1 centered, 2 body sways left below fixed head, 3 center, 4 sways right. Keep torso short and all four paws distinct. No human hand.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

## 过渡动作

### 19. 坐下 → `sit_down.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Start in neutral standing; bend the hind legs; hips lower and tail follows; finish seated with both front paws planted.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

### 20. 起身 → `stand_up.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Start seated; lean weight forward onto forepaws; lift hips and straighten rear legs; end in the neutral standing profile used by the walk.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

### 21. 被撸 → `petted.png`（6 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front on. Sit neutral; ears lower slightly; blink; contented half-lidded eyes; relax shoulders; return seated neutral. No hands or effects.

One landscape transparent animation contact sheet with exactly 6 carefully distinct full-body poses, arranged in 3 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 3072×512, 512×512 per frame; grounded baseline y=480.
```

## 穿梭、便签和传文件

### 22. 叼包裹走路 → `walk_parcel.png`（8 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Repeat the ordinary eight walk phases: near contact, settle, pass, far reach, far contact, settle, pass, near reach. Carry one small plain kraft-paper parcel by its loop; keep it attached and below the eye.

One landscape transparent animation contact sheet with exactly 8 carefully distinct full-body poses, arranged in 4 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 4096×512, 512×512 per frame; grounded baseline y=480.
```

### 23. 探头 → `peek.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Stay low on all fours; lean forward; extend head and nose to the right with eye visible; hold the peeking pose. No wall or cover.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

### 24. 贴便签 → `stick_note.png`（5 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Hold a small blank pale sticky note in mouth; transfer it to one front paw; extend the note with the same paw; press it against an invisible vertical surface; pull that paw back. No wall or text.

One landscape transparent animation contact sheet with exactly 5 carefully distinct full-body poses, arranged in 3 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Leave the bottom right cell completely empty. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2560×512, 512×512 per frame; grounded baseline y=480.
```

### 25. 委屈 → `sad.png`（3 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front on. Sit still; gaze down and tilt ears outward slightly; hold with low tail and a small downturned mouth. No tears or effects.

One landscape transparent animation contact sheet with exactly 3 carefully distinct full-body poses, arranged in 3 equal columns and 1 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 1536×512, 512×512 per frame; grounded baseline y=480.
```

## 闲时玩耍

### 26. 打滚 → `roll.png`（6 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: front three-quarter. Sink onto one flank; curl paws gently; roll belly up; rotate to opposite flank; tuck paws under; finish in a low settled stance. Tail follows with a slight delay. Keep all four limbs attached and do not add limbs.

One landscape transparent animation contact sheet with exactly 6 carefully distinct full-body poses, arranged in 3 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 3072×512, 512×512 per frame; grounded baseline y=480.
```

### 27. 扑 → `pounce.png`（6 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Crouch low and fix gaze; shift weight back; spring forward; stretch both forepaws quietly toward an invisible target; forepaws make contact; settle low. Keep the body pivot stable and no target.

One landscape transparent animation contact sheet with exactly 6 carefully distinct full-body poses, arranged in 3 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 3072×512, 512×512 per frame; grounded baseline y=480.
```

## 宠物之间的互动

### 28. 蹭蹭 → `nuzzle.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. 1 stand in close approach, 2 gently extend head forward, 3 extend nose a little farther right with nose tip clearly visible, 4 return to the start. A short tender rubbing motion, body stationary. No props or partner.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

### 29. 邀玩 → `play_bow.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Stand alert; slide forepaws forward; bow with chest low and rump up; hold a playful bow, tail tip lifting a little. Rump remains above chest.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

### 30. 快跑 → `run.png`（6 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. Gather with all paws close; push off from hind paws; stretch forward suspended; near front contact; hind paws swing underneath; gather for seamless loop. Natural fox gallop.

One landscape transparent animation contact sheet with exactly 6 carefully distinct full-body poses, arranged in 3 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 3072×512, 512×512 per frame; grounded baseline y=480.
```

### 31. 击掌 → `high_five.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. 1 support on all paws, 2 lift the near forepaw, 3 move the same paw forward above shoulder, 4 keep the paw raised and tip its palm toward the viewer with a clearly visible contact center. Exactly three other supporting paws. No partner.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

## 窗口花园

### 32. 浇花 → `water.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. The fox sits on its haunches with both front paws holding one round teal #5FA8A0 watering can in front of its chest, dark brown outline, top round handle, and a long narrow right-pointing spout. 1 lift can, 2 begin to tip, 3 point the spout about 35 degrees down-right, 4 hold the same orientation and blink contentedly. No drawn water, drops, plant or pot. The tip of the spout in frame 4 must be clear and one of the rightmost points.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

### 33. 收获 → `harvest.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. 1 stand on all fours watching the upper right, 2 stand on hind legs and reach upward to right with a single open front paw, 3 pull that same front paw back to the chest, 4 sit on haunches with both front paws held together in front of chest and gently closed smiling eyes. No object in paws, no flower, fruit, basket or plant.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```

### 34. 嗅一嗅 → `sniff.png`（4 帧）

```text
Use case: stylized-concept. Draw the SAME original little red fox Ju-Wei from the attached approved model sheet. Character identifiers: rounded softly triangular erect ears with dusty pink centers, short softly tapered fox muzzle and slightly tufted cheeks, persimmon orange body, warm ivory muzzle, jagged ivory chest bib and single large ivory brush-tail tip. Tiny oval solid warm brown eyes, small nose, simple soft mouth, no scarf, clothing or accessory. Warm brown rounded outlines and matte flat colours. Fox anatomy, exactly four attached limbs whenever seen, compact low torso, rounded pads, nonhuman. Maintain the same scale of head and ears across all poses, without stretching limbs. Project the long tail in a relaxed arc if needed, with the white end fully visible.

View: right profile. 1 stand and lower its short muzzle slightly, 2 bring nose down close to the floor while half closing its eyes, 3 nose almost touches the floor with subtle tail wiggle expressed only by pose, 4 lift its head, perk ears and raise one forepaw after finding something. Do not draw any floor, seed, dirt, holes, wiggle marks, sparkles or punctuation.

One landscape transparent animation contact sheet with exactly 4 carefully distinct full-body poses, arranged in 2 equal columns and 2 equal rows. Reading order left to right, then top to bottom. Each pose wholly contained in its cell with generous gutters: all ears, paws and one tail visible. Body pivot and grounded baseline consistent. No panel lines, terrain, shadow, text, motion marks, bubbles, effects, or extra objects. Real transparent alpha. Final exported strip is 2048×512, 512×512 per frame; grounded baseline y=480.
```
