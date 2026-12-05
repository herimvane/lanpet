# 竹糯生图提示词

竹糯是只办事认真、动作慢半拍的 Q 版大熊猫。识别特征为奶白圆脸、墨灰圆耳和眼圈、竹青三角领巾。每张图用同一只熊猫作角色参考。

## 使用方法

1. 先用第 0 条生成 `reference.png`，生成动作时把它作为参考图。
2. 生成时用多列或多行排布，导出时从左到右、从上到下依次取图，组合成透明横向长条。每格 512×512，接地的脚底线为 y=480，侧面动作朝右。
3. 调尺寸时以头部为参照，正面和侧面分别校准。蹲下、伸展、滚动和腾空保留动作本身的高度差，每一帧的脸、四肢和领巾保持同一体型下的比例。
4. 看清每一帧的四肢。抬起来的前爪只有一个位置，坐姿从地面往上检查两只后脚和两只前爪是否分明。

## 0. 角色设定图 → `reference.png`

```text
Use case: stylized-concept. Production character turnaround for Zhūnuò, an entirely ORIGINAL gentle young GIANT PANDA desktop pet in a clean Q-style Japanese chibi kawaii cartoon visual language. Soft giant panda anatomy: an oversized broad round head (55–58 percent of total seated height), distinctly small circular charcoal ears set wide apart, cheeks broad, pear-shaped fluffy small body, very short rounded paws, small ivory puff tail. Four limbs total, two forepaws and two hind feet only in any full-body figure. Warm milk ivory #F4EADD head, short muzzle, belly and rump; warm ink charcoal #454144 small round ears, shoulder saddle, legs and eye patches. Both eye patches are bean-shaped falling inward, rounded broad at bottom and a little tapered at the top, distinctly panda, eyes are low-set round warm brown-black WITH TWO CREAM GLINTS and a subtle warmer lighter brown iris, crisp outline enough to keep visible from dark patch. Blush extremely subtle apricot only at lower cheek outside eye patch, a tiny warm dark panda nose, understated mouth. Single muted BAMBOO SAGE GREEN #76937C SHORT TRIANGULAR SOLID NECKERCHIEF tied around neck, small knot on back, no pattern or tag. Add a short isolated ash gray #716B69 inner edge highlight on outer curve of dark ears and shoulder, so silhouette remains distinct against a dark desktop. Strong even softly rounded outline in warm deep brown-gray #413834, around 3.5–4 percent of full seated pose height, clear dark outline around pale parts, flat matte patches only, may have one subtle flat shade. Slow and placid, roused by an errand: an understated content smile and very small expressive brows. No resemblance to existing animated commercial panda characters, no clothing other than scarf, no accessory at ears, no bamboo stalks or other objects.
Precisely TWO rows and THREE columns, generous genuinely transparent gutters. Top row left to right: orthographic full-body FRONT seated with arms low and hind feet slightly out, strict 90-degree SIDE full body standing on four paws looking RIGHT, and full orthographic BACK seated showing black shoulders, small ivory tail and visible small scarf tie at back, no human garments. Three whole poses use the same overall proportions, clean independent silhouettes, same aligned base, nothing extending outside its panel. Lower row: exactly three smaller front/three-quarter head-and-neck expression studies with scarf visible, in reading order: sleepy blink with completely relaxed eyebrows and tiny smile, alert face of someone who just remembered an errand with round eyes and a tiny puzzled open mouth, closed-eye satisfied smile. Real transparent alpha around every figure. No floor, shadows, color backdrop, paint texture, gradient coloring, labels, text, panel lines, vignette or watermark. Make panda eyes and small neckerchief clearly readable at 150 pixels square.
```

---

## 第一批 · 必需动作

### 1. 坐着待机 → `idle_sit.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for idle_sit. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Straight front sitting. 1 ordinary open eyes and both forepaws resting halfway down the cream tummy, two rear soles at floor; 2 slow inhale lifts shoulders a little, eyes half-lidded; 3 blink eyes closed; 4 eyes open as shoulders relax. Paws and skull same size throughout.
```

### 2. 走路 → `walk.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Animation sprites for walk. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 8 complete separate poses in exactly 4 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile, slow weighty FOUR-LEGGED walk. 1 near forepaw lands, 2 weight settles, 3 far forepaw swings ahead, 4 far forepaw contacts, 5 near rear paw follows, 6 near forepaw pulls off ground, 7 near forepaw reaches, 8 near forepaw about to touch. Four paws, two of each. Keep the head identical in size, each cel full animal.
```

### 3. 跳跃 → `jump.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. Animation sprites for jump. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 5 complete separate poses in exactly 3 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Leave the last cell blank and transparent. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile. 1 compact four-paw crouch. 2 push upward with back legs and extend both forepaws ahead/up. 3 descend nose down with paws towards floor. 4 forepaws touch before rear paws. 5 stable on all four. Head stays same size. Do not add motion effects. PRODUCTION GEOMETRY OVERRIDE: Keep head and body at common size across all five. Most important geometry: in takeoff position, panda is a heavy and nearly HORIZONTAL quadruped sailing slightly up toward the right, spine only ~18 degrees above horizontal, NOT a tall vertical body, no standing upright; nose is ahead and only moderately above hips. Draw full on-model head large, forepaws at moderate height and hind legs stretching backward. His shape at peak should be no taller than his four-leg stand at that same camera scale. The five frames are neutral low crouch, moderately diagonal takeoff, horizontal descending, forepaws close to floor, four paws grounded. Plenty clear alpha between silhouettes.
```

### 4. 下落 → `fall.png`（2 帧）

最终条图为 1024×512。

```text
Use case: stylized-concept. Animation sprites for fall. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 2 complete separate poses in exactly 2 columns and 1 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile, two airborne poses. 1 body tipped down with forepaws reaching, two rear feet spaced behind. 2 forepaws reach more directly down, rear paws tuck under. No ground, limbs not duplicated.
```

### 5. 落地 → `land.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Animation sprites for land. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 3 complete separate poses in exactly 3 columns and 1 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile. 1 forepaws make contact while rear paws still above. 2 both sets of legs bend and chest dips. 3 legs extend back to solid standing. Same head size.
```

### 6. 被拎起 → `dangle.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for dangle. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Front view with implied grip at nape. Head fixed in place, two forepaws and two rear feet hang slack. Frame 1 neutral, 2 lower body sways left a little, 3 crosses center, 4 swings a little right. No external hand, no tool. Four paws only. PRODUCTION GEOMETRY OVERRIDE: Keep exactly the same head diameter and skull size in all four. Make the hanging panda unusually compact, with very short relaxed forelimbs extending over its tummy, and short bent hind feet right below the tummy, a little loose but not extended straight downward. Do not elongate the torso, which stays as compact and plump as seated reference. Height of whole figure from ears to feet must remain equivalent to the original seated pose. Same very large head dominates; head is more than half the total figure height. From FRONT view the pose floats with implied scruff support, lower body sways left, center and right. Nothing to show it being held. Two arms and two hind feet only.
```

### 7. 敲门 → `knock.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for knock. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile. 1 balanced three support paws with near forepaw lifting. 2 that same forepaw reaches straight right to tap an invisible door, 3 retract partway, 4 draws back. No wall. The moving forepaw exists in only one position in each picture.
```

### 8. 开心 → `happy.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for happy. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Front viewed as a small joyous bounce. 1 compress gently into seated stance. 2 springs into air with two forepaws open and two rear feet dangling. 3 smile with closed eyes at the hop's apex, forepaws close to tummy. 4 lands in a seated stance. Never draw the resting forepaws under the raised ones.
```

---

## 第二批 · 推荐动作

### 9. 坐下 → `sit_down.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for sit_down. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile. 1 standing on all four with head neutral. 2 bend rear knees and shift weight rearward. 3 hips descend onto the floor. 4 settle into seated panda posture with tiny forepaws bent above hind toes. The anatomy and head size stay the same.
```

### 10. 起身 → `stand_up.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for stand_up. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile. 1 seated. 2 lean forward to place two forepaws. 3 raise hips and plant two rear paws. 4 neutral stance on all four. Precisely match the scale of the reverse sitting movement.
```

### 11. 睡觉 → `sleep.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for sleep. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile, asleep curled low with face to right near forepaws, rear paws tucked, very slight slow inhaling to exhaling sequence over four similar cels. Simple scarf visible. All parts including ears and small cream tail remain complete. No bed or symbols.
```

### 12. 打哈欠 → `yawn.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. Animation sprites for yawn. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 5 complete separate poses in exactly 3 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Leave the last cell blank and transparent. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict front sitting. Two arms gently rest against belly with two hind feet on floor. 1 lids heavy, 2 chin slightly up and mouth barely opens, 3 yawns wide with eyes shut, 4 relaxes down, 5 returns to content near-neutral. Head size remains unchanged.
```

### 13. 洗脸 → `groom.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Animation sprites for groom. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 6 complete separate poses in exactly 3 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict frontal view, seated straight onto broad hindquarters. In EVERY frame TWO clearly identifiable short forearms with black fur attached at the shoulders are the ONLY front limbs; at floor level two separate rear feet ONLY, on outer edges of a wide plain cream belly with NO central forepaw lines or toes. Raised arms REPLACE the lowered arms. 1 both front paws held above knees; 2 the SAME two front paws touch muzzle; 3 the SAME paws rub cheeks outward with eyes closed; 4 paws drift back toward muzzle; 5 one paw brushes ear and one is held at chest; 6 lower both front paws onto upper thighs, clearly above separate hind feet. Do not add paws to an existing four-paw stance. No extras, no third forearm, no fifth or sixth limb.
```

### 14. 伸懒腰 → `stretch.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Animation sprites for stretch. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 6 complete separate poses in exactly 3 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile, six cels. 1 standing, 2 front paws extend gently, 3 chest low, 4 chest at lowest and rump a bit high, 5 recover, 6 standing. Front paws on floor throughout, no duplication of the same paw.
```

### 15. 东张西望 → `look_around.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Animation sprites for look_around. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 6 complete separate poses in exactly 3 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Front torso and paws stay fixed in the same seated size. 1 straight ahead, 2 eyes glance image-left, 3 slight head turn left with both eyes visible, 4 front again, 5 eyes glance right, 6 slight head turn right. Use the same two arms fixed on cream belly and only two hind feet.
```

### 16. 撒娇 → `love.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for love. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Front seated. 1 warm little smile, 2 TWO front paws meet near chest and torso leans, 3 SAME forepaws touch one cheek softly with happy closed eyes, 4 relax them back toward belly. ONLY two hind feet on ground with no extra drawn front paws elsewhere. No hearts or other effects.
```

### 17. 被摸头 → `petted.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Animation sprites for petted. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 6 complete separate poses in exactly 3 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Front seated relaxed, both forepaws rest against belly above the hind feet. 1 half-lidded, 2 lean slightly into implied touch, 3 close eyes in smile, 4 lower head a little, 5 return towards center, 6 soft open eyes. No hand and no extras.
```

### 18. 探头 → `peek.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for peek. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile. 1 crouch with neck retracted, 2 lift head and reach a little forward, 3 nose furthest right and eye wide, 4 retract some. Complete silhouette, no screen edge actually drawn.
```

### 19. 贴便签 → `stick_note.png`（5 帧）

最终条图为 2560×512。

```text
Use case: stylized-concept. 5-frame STICKY-NOTE animation for EXACT chibi giant panda Zhūnuò from attached model. Five entirely separate complete whole-body poses in a rigid 3x2 grid; last cell blank, generous gutters. EVERY pose strict 90-degree right profile, one eye visible and nose points right. Anatomy exactly two front arms and two hind feet (no extra). Match same on-model size of round ivory head with charcoal eye patches and ears; graphite shoulders and paws and short sage triangular scarf. Most important: panda is SHORT WITH BENT LEGS and LARGE HEAD in all five cels. Keep knees deeply bent and rump very low during the reach, keep the SAME TOTAL HEIGHT AS CELS 1 and 5 EVEN AS HE REACHES, no standing tall or stretching out the torso. Arms move forward at low shoulder height, no need to reach above head. Head stays the identical size in all 5 cells. Body and both rear feet aligned. Frame 1 very squat on two hind feet, one tiny blank pale-yellow note held low at chest with the two raised forepaws. Frame 2 still in a low squat, bring note up slightly toward right. Frame 3 reach the two paws HORIZONTALLY forward toward right at chest height and press little note flat on imagined wall, use short arms. Frame 4 pat note with near front paw at chest height while dropping back. Frame 5 plop into a relaxed SEATED pose on rump, two hind feet on floor, both forepaws hovering above feet against belly, note is now absent and panda smiles. No drawing actual wall or floor, no text or motion symbols, no human or props except the little pale note. Clear deliberate warm dark outlines, flat matte colors, real transparent background.
```

### 20. 叼纸条走路 → `walk_note.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Animation sprites for walk_note. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 8 complete separate poses in exactly 4 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict 90-degree right profile, a bipedal panda taking very short steps on two rear feet, with his only TWO forepaws holding ONE small pale yellow blank square sticky note against chest. Keep paper held, front paws off ground. Eight poses: near foot lands, weight shifts, far foot swings past, far foot reaches, far foot lands, weight shifts, near foot passes, near foot reaches. No other props or labels.
```

### 21. 叼包裹走路 → `walk_parcel.png`（8 帧）

最终条图为 4096×512。

```text
Use case: stylized-concept. Eight clearly separated desktop animation poses of the SAME chibi giant panda Zhūnuò. The first input is the exact model and colors (milk-ivory, charcoal patches, sage triangle scarf). Second input is the companion walk_note gait (attach walk_note.png as a pose guide) for spatial proportions and geometry only. Replace the paper note with ONE SMALL TAN KRAFT BOX held with BOTH front limbs, retain geometry. Big squat panda, head large and takes AT LEAST 63 percent of body height while walking upright low on hind feet. SHORT and COMPACT body, short bent hindlegs, so long step is strictly forbidden. A slow comic side-on shuffle while holding a tiny parcel at chest with both forepaws. Keep rump low and step small in every cel, avoid long thighs and torso. Match head size and body height across every cel. Strict 90-degree right side profile, one eye visible. All poses occupy EXACT 4-column by 2-row grid, eight complete full-body poses, generous transparent gutters. Near foot touches, shift weight, far foot passes, far foot extends, far foot touches, shift weight, near foot passes, near foot extends. Exactly two front and two rear limbs with no duplicates, only rear feet touch the floor. Box is smaller than head's eye patch pair and is always held. Warm bold rounded flat cartoon lines, no gradients, no ground, no effects, no text or grid. Fully transparent background.
```

### 22. 打招呼 → `wave.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for wave. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Front seated, lift only one near arm (screen-left); the other arm rests above the right hind foot and stays put. 1 raise one palm, 2 tilt palm out, 3 curl palm inward with a little smile, 4 halfway again. Exactly two arms and two feet, no grounded duplicate of raised forepaw.
```

### 23. 好奇 → `curious.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Animation sprites for curious. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 3 complete separate poses in exactly 3 columns and 1 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Front sitting. 1 calm, 2 opens eyes slightly more with a questioning brow, 3 gentle head tilt. Two forepaws stay on belly and two hind feet stay in place. No question marks.
```

### 24. 惊讶 → `surprised.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Animation sprites for surprised. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 3 complete separate poses in exactly 3 columns and 1 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Front view. 1 calm seated, 2 a small flinch with TWO arms spread and TWO hind feet briefly in air, 3 plop back down with eyes wide and mouth a small O, two front paws up against chest. Exactly four limbs, two rear feet only supporting when landed.
```

---

## 第三批 · 可选动作

### 25. 委屈 → `sad.png`（3 帧）

最终条图为 1536×512。

```text
Use case: stylized-concept. Animation sprites for sad. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 3 complete separate poses in exactly 3 columns and 1 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Front sitting. 1 content mouth fades, 2 head dips, 3 shoulders slouch and paws join over belly with small downturned mouth. No floating tears, same head size.
```

### 26. 打滚 → `roll.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Animation sprites for roll. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 6 complete separate poses in exactly 3 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile at start and end, head generally stays toward right. 1 lying on side ready, 2 roll outward, 3 belly completely up showing two forepaws and two hind feet, 4 roll beyond back onto far side, 5 belly down, 6 seated again, can give a small wave with one forepaw. Only four total limbs, no duplicate arms.
```

### 27. 扑 → `pounce.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Six-frame production sprite contact sheet for Zhūnuò, exact same original warm ivory and charcoal chibi giant panda with sage green neckerchief in the attached character model. Keep the BIG ROUND HEAD exactly as large as his side walking pose, approximately 55 to 60 percent of the WHOLE SILHOUETTE WIDTH from tail to nose in EVERY frame. Very compact short torso, tiny paws, squat bouncy body shape. The movement is a SHORT PLAYFUL POUNCE IN PLACE, barely a hop in distance. Do not give him a stretched-out body or small head. Forepaws stay BELOW muzzle and inside nose line if extended; hind paws stay near rump. Right-facing side profile with one eye in all six frames, camera held still, main skull size constant. Frame 1 the shoulders crouch only a little, eyes look right. Frame 2 hips coil under body. Frame 3 chubby body pushes off with bent rear legs. Frame 4 all feet airborne in a soft low forward hop, torso stays compact with rear feet tucked, short front paws reach a little forward and down under the big right-facing head. Frame 5 paws angle down, back feet gather, still compact. Frame 6 soft crouched landing with forepaws down. Use only two forelegs and two hind legs, with no duplicate limb. Six separated fully visible full-body silhouettes in a regular 3 columns by 2 rows grid, fully transparent margins, keep characters same scale. Outer outline dark warm brown and intentionally thick, clean warm neutral colors, no wall, ground, cast shadows, signs, effects, panel lines, props, or other characters.
```

---

## 第四批 · 宠物互动

### 28. 蹭蹭 → `nuzzle.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for nuzzle. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict RIGHT profile, gently reach right. 1 ordinary stance, 2 begins to reach with muzzle, 3 leans farthest and eyes closed with SMALL DARK NOSE AT THE RIGHTMOST PIXEL OF THE ENTIRE SILHOUETTE, both forepaws BELOW cheek and left of nose, 4 retracts. Preserve neckerchief. No effects or other creature.
```

### 29. 邀玩 → `play_bow.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Animation sprites for play_bow. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 4 complete separate poses in exactly 2 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile. 1 reach forepaws right, 2 chest off floor but lower than raised rump, 3 small eager chest bounce, 4 repeats middle bow. No paws duplicated and no frame crop.
```

### 30. 快跑 → `run.png`（6 帧）

最终条图为 3072×512。

```text
Use case: stylized-concept. Animation sprites for run. Match the exact original Q-style giant panda Zhūnuò from the attached turnaround: warm milk ivory body and head, rounded bean-shaped charcoal eye patches and very round ears, graphite shoulders and paws with discreet gray rim highlights, short SAGE GREEN triangular neckerchief, circular plump face and short limbs. Only FOUR limbs in any pose, two front and two hind. Gloss-free flat opaque colors and well-defined strong warm dark outlines, a little thicker than reference, about 4 percent of standing pose height so contours remain readable at 150 px. Draw ONLY 6 complete separate poses in exactly 3 columns and 2 rows, reading order left to right then next row, each with generous transparent negative space and entire silhouette including ears, paws, and tail. Match head size and camera distance between all frames, with similar scale to reference, derive silhouette change from pose. No frame lines or markings. Genuine transparent alpha, no floor, vignette, shadows, lettering, exterior effects or props except an explicitly requested note or parcel. Strict right profile enthusiastic lumbering gallop on four paws. 1 rear feet drawn in, 2 push off and forepaws reach, 3 clearly airborne stretched forward, 4 forepaws first contact, 5 hind paws swing forward, 6 hind paws reach floor. No motion trails or effects; preserve same head size.
```

### 31. 击掌 → `high_five.png`（4 帧）

最终条图为 2048×512。

```text
Use case: stylized-concept. Produce a four-frame HIGH FIVE animation for the same original chibi giant panda Zhūnuò as the attached reference. Exact same circular head and eye patch shapes, warm ivory and graphite monochrome with small sage green scarf, bold warm brown outlines. Whole body strict 90-degree RIGHT-facing profile for all four cells, one eye, limbs distinctly attached. Four drawings in equal 2 by 2 grid with ample transparent gaps. The panda's HEAD remains the exact same size in ALL FOUR cells. Panda is a large headed short legged and very squat character. For the high five he rocks onto both seated hindquarters and two hind feet, like a short toddler SITTING UP ON HIS BOTTOM, keep his rump low, almost touching floor. Maintain the SAME TOTAL HEIGHT as the starting neutral pose, max 3 percent taller in final pose, by the rump staying low with hind legs bent, and keep exactly ONE open hand raised to about eye height (not taller than ears). Frame 1 neutral on all four, nose towards right. Frame 2 tip backward slowly to rest on hindquarters, front paws leave ground. Frame 3 lift near forepaw forward to cheek height, far forepaw stays against chest. Frame 4 fully reach the ONE near forepaw forward and diagonally up to the RIGHT of nose (slight gap between muzzle and raised paw, pad visible as a small muted coral pink oval), keep both hind feet and rump low at same floor height as previous cels. Head remains large, unchanged throughout, eyes and scarf on-model. NO duplicate foreground arms or paws, only four legs total. No drawn ground, hand of any other character, motion marks, props, labels, pop star, grid, or background. Genuine transparent alpha. Only a clean isolated whole panda per cell.
```

---

## 成图后的接触点

- `nuzzle.png` 第 3 帧取朝右的鼻尖 `[477, 229]`。
- `high_five.png` 第 4 帧取伸出的前爪爪垫中央 `[387, 277]`。
- `idle_sit.png` 第 3 帧取画面右侧脸颊 `[386, 280]` 和左侧脸颊 `[128, 280]`。
- `dangle.png` 的后颈抓点为 y=308。侧面站姿去掉尾巴后的身体半宽为 183 像素。

```powershell
lanpet.exe --check-pet .\zhunuo --render-sheet .\zhunuo-check.png
```
