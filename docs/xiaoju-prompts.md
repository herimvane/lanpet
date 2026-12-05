# 小橘生图提示词（可直接复制）

每个代码框就是一条完整的消息，整段复制发给生图工具即可。

## 使用方法

1. **先发第 0 条**生成角色设定图，多试几次直到满意。
2. 之后每一条都要**附上这张设定图**一起发，保证每个动作都是同一只猫。
3. 一次只发一条、只要一张图。
4. 工具有"负面提示词"输入框的话，把下面这段填进去：

```
realistic, 3D render, photo, gradient background, ground, cast shadow, text, watermark, signature, multiple different cats, inconsistent markings, extra limbs, cropped head, cropped tail, blurry, thick heavy shading
```

5. 生成的图按每条标题里的文件名保存，放到 `lanpet/sprites/` 文件夹。实际帧数和要求不一样时，在文件名里写上帧数，例如 `walk_6.png`。

**检查要点**：每帧是不是同一只猫（花纹、围巾一致）；角色大小是否一致；脚底是否在同一高度；侧面动作是否朝右。

---

## 0. 角色设定图（最先做）

```
请生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Character design sheet / turnaround: front view sitting, side view standing facing right, back view, on a plain #00FF00 green background, same character in all views, consistent markings and neckerchief, evenly spaced, full body, no text.
```

---

## 基础动作（先做这 4 个）

### 1. 坐着待机 → `idle_sit.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view, sitting calmly facing the viewer, gentle breathing idle loop, tail slowly swaying. Frame 1: normal sitting pose. Frame 2: body slightly puffed (breathing in), tail swayed left. Frame 3: normal pose with eyes closed (blink). Frame 4: body slightly smaller (breathing out), tail swayed right.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 2. 走路 → `walk.png`（8 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view walking to the right, natural cat walk cycle, legs alternating, body gently bobbing, tail up with a soft S-curve. Standard four-legged walk cycle in 8 frames, diagonal legs alternate, head and tail bob slightly with each step with a small delay, frame 8 loops seamlessly back to frame 1.

Sprite sheet, 8 frames in a single horizontal row, each frame 512x512 (whole image 4096x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 3. 叼纸条走路 → `walk_note.png`（8 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view walking to the right with exactly the same walk cycle, holding a small folded white paper note in its mouth. Same 8-frame walk cycle as a normal walk, diagonal legs alternate, the paper note stays in the mouth and bobs with the head, frame 8 loops back to frame 1.

Sprite sheet, 8 frames in a single horizontal row, each frame 512x512 (whole image 4096x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 4. 睡觉 → `sleep.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, curled up sleeping in a loaf, tail wrapped around the front of the body, head resting on the front paws, eyes peacefully closed. Slow breathing loop: Frame 1: normal. Frame 2: body slightly puffed. Frame 3: body most puffed. Frame 4: body slightly puffed.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 闲时动作

### 5. 东张西望 → `look_around.png`（6 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, curiously looking left and right. Frame 1: looking straight ahead. Frame 2: head turning to the left. Frame 3: looking left. Frame 4: back to center. Frame 5: head turning to the right. Frame 6: looking right.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 6. 洗脸 → `groom.png`（6 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, washing its face with one softly curved front paw, eyes closed, tiny pink tongue. Frame 1: lifting one front paw. Frame 2: paw at the mouth, licking. Frame 3: paw wiping over the cheek. Frame 4: licking again. Frame 5: paw wiping over the ear. Frame 6: putting the paw down.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 7. 伸懒腰 → `stretch.png`（6 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, big cat stretch: front legs reaching forward, head low, back curved, rear end raised. Frame 1: standing. Frame 2: front paws reaching forward. Frame 3: chest lowered, rear raised. Frame 4: full stretch, eyes squinting, mouth open. Frame 5: coming back up. Frame 6: standing.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 8. 打哈欠 → `yawn.png`（5 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, big sleepy yawn. Frame 1: sitting, drowsy. Frame 2: mouth opening, eyes squinting. Frame 3: mouth wide open, head tilted up, ears pressed back. Frame 4: mouth closing. Frame 5: sleepy blink.

Sprite sheet, 5 frames in a single horizontal row, each frame 512x512 (whole image 2560x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 9. 撒娇 → `love.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, affectionate and happy, eyes closed in a smile, head tilted, a small pink heart floating above the head. Frame 1: head tilted, smiling with closed eyes. Frame 2: a small heart appears. Frame 3: the heart floats up and grows. Frame 4: the heart fades out.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 互动和表情

### 10. 开心 → `happy.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view, very happy, eyes closed in ^ ^ smiling shape, mouth open, a little hop, short yellow sparkle lines near the head. Frame 1: crouching slightly. Frame 2: hopping off the ground. Frame 3: highest point with sparkle lines. Frame 4: landing back down.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 11. 好奇 → `curious.png`（3 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, head tilted with curiosity, a brown question mark "?" above the head. Frame 1: normal. Frame 2: head tilts, question mark appears. Frame 3: head tilted more.

Sprite sheet, 3 frames in a single horizontal row, each frame 512x512 (whole image 1536x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 12. 惊讶 → `surprised.png`（3 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view, startled: eyes wide open as white circles with small dark pupils, ears up, a red exclamation mark "!" above the head. Frame 1: normal. Frame 2: body suddenly stretches up, eyes wide, exclamation mark appears. Frame 3: settling down slightly, still surprised.

Sprite sheet, 3 frames in a single horizontal row, each frame 512x512 (whole image 1536x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 13. 打招呼 → `wave.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, waving hello with one round paw raised beside the face, smiling. Waving loop: Frame 1: paw tilted left. Frame 2: paw in the middle. Frame 3: paw tilted right. Frame 4: paw in the middle.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 14. 敲门 → `knock.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, rising slightly on the hind legs, tapping on an invisible door in front of it with one front paw. Frame 1: raising the paw. Frame 2: paw tapping forward. Frame 3: paw pulled back. Frame 4: tapping forward again.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 物理动作

### 15. 跳跃 → `jump.png`（5 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, jumping. Frame 1: crouching low to gather power. Frame 2: hind legs pushing off, body stretching up. Frame 3: in the air with legs tucked. Frame 4: in the air, legs extending to land. Frame 5: landing with body squashed.

Sprite sheet, 5 frames in a single horizontal row, each frame 512x512 (whole image 2560x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 16. 下落 → `fall.png`（2 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, falling through the air, body slightly stretched, ears and tail blown upward, surprised face. Two alternating frames: ears and tail flutter slightly.

Sprite sheet, 2 frames in a single horizontal row, each frame 512x512 (whole image 1024x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 17. 落地 → `land.png`（3 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, landing on the ground. Frame 1: just touched down, body squashed. Frame 2: bouncing back, slightly stretched. Frame 3: back to normal standing.

Sprite sheet, 3 frames in a single horizontal row, each frame 512x512 (whole image 1536x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 18. 被拎起 → `dangle.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view, being held up by the scruff of its neck, hanging down by gravity, legs dangling limply, tail hanging and swinging, ears slightly back, puzzled face, no hand or person visible. Gentle swinging loop left and right, legs and tail follow with a slight delay.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 第二批：过渡动作（最优先，让坐下和走开不再跳变）

### 19. 坐下 → `sit_down.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

The kitten stops walking and sits down, turning from a side view (facing right) to a front view facing the viewer. Frame 1: side view facing right, standing still at the end of a step (same pose as the first frame of walking). Frame 2: hind legs bending, hips lowering, body starting to turn towards the viewer. Frame 3: hips almost down, three-quarter view. Frame 4: sitting, front view facing the viewer, exactly the same pose as the normal sitting idle.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 20. 起身 → `stand_up.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

The kitten gets up from sitting and turns to walk away to the right: from a front view to a side view facing right. Frame 1: sitting, front view facing the viewer (same as the normal sitting idle). Frame 2: lifting its hips, body starting to turn to the right. Frame 3: standing up, three-quarter view. Frame 4: side view facing right, standing and ready to walk (same pose as the first frame of walking).

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 21. 被撸 → `petted.png`（6 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, being stroked by an invisible hand: eyes closed in bliss, pushing its head up and sideways as if rubbing against the hand, ears relaxed, cheeks a little more blushed, purring, one or two tiny pink hearts. Gentle loop: Frame 1: eyes closed, head tilted left. Frame 2: head pushing up. Frame 3: head tilted right. Frame 4: head pushing up, a tiny heart appears. Frame 5: head tilted left, heart floats up. Frame 6: head back to center, heart fades.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 第二批：配合穿梭、便签和传文件

### 22. 叼包裹走路 → `walk_parcel.png`（8 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view walking to the right with exactly the same walk cycle, carrying a small brown cardboard parcel tied with string in its mouth. Same 8-frame walk cycle as a normal walk, diagonal legs alternate, the parcel stays in the mouth and bobs with the head, frame 8 loops back to frame 1.

Sprite sheet, 8 frames in a single horizontal row, each frame 512x512 (whole image 4096x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 23. 探头 → `peek.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, crouching low with the body stretched forward and the head poking forward curiously, as if peeking around a corner; ears up, big curious eyes. Frame 1: crouched low, head starting to poke forward. Frame 2: head stretched forward, looking. Frame 3: same, eyes blink. Frame 4: same, ears twitch.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 24. 贴便签 → `stick_note.png`（5 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, standing up on its hind legs and pressing a small yellow sticky note onto an invisible wall in front of it with both front paws. Frame 1: standing, holding the yellow note in its mouth. Frame 2: rising on hind legs, taking the note in its front paws. Frame 3: stretching up and pressing the note forward and up. Frame 4: patting the note flat with one paw. Frame 5: back on four paws, looking up at it proudly.

Sprite sheet, 5 frames in a single horizontal row, each frame 512x512 (whole image 2560x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 25. 委屈 → `sad.png`（3 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, sad and disappointed: ears drooping down to the sides, eyes looking down and a little watery, small frown, tail lying flat on the ground. Frame 1: sitting, ears starting to droop. Frame 2: ears fully down, eyes watery with a small tear sparkle. Frame 3: a small sigh, shoulders slumped.

Sprite sheet, 3 frames in a single horizontal row, each frame 512x512 (whole image 1536x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 第二批：闲时玩耍

### 26. 打滚 → `roll.png`（6 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view, rolling over playfully on the ground. Frame 1: lying on its side, facing right. Frame 2: rolling onto its back, paws in the air. Frame 3: on its back, belly up, wiggling happily. Frame 4: rolling further over. Frame 5: back on its belly. Frame 6: sitting up with a happy face.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 27. 扑 → `pounce.png`（6 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, a playful hunting pounce at something on the ground ahead of it. Frame 1: crouched low, eyes fixed forward. Frame 2: rear end wiggling to the left. Frame 3: rear end wiggling to the right. Frame 4: leaping forward. Frame 5: in the air, front paws reaching forward. Frame 6: landing with both front paws pressed down on the target.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 第三批：和别的宠物一起玩（可选）

### 28. 蹭蹭 → `nuzzle.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, leaning forward with the neck stretched out, gently nuzzling something just in front of its nose (nothing is drawn there), eyes closed happily, a soft smile; the tip of the nose is the front-most point. Frame 1: leaning forward, nose reaching out. Frame 2: nose rubbing up a little, head tilted. Frame 3: nose rubbing down, eyes closed in a happy curve. Frame 4: back to frame 1, ears relaxed. No hearts or other effects in the picture; only this one character.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 29. 邀玩 → `play_bow.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, a play bow inviting a friend to play: front legs and chest pressed low to the ground, rear end raised high, tail up and wagging, happy open mouth, eyes bright. Frame 1: dropping into the play bow. Frame 2: full play bow, tail to the left. Frame 3: same, a little bounce, tail to the right. Frame 4: same as frame 2. Only this one character.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 30. 快跑 → `run.png`（6 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view running fast to the right, playful chase: a bounding gallop, longer strides than walking, body stretched out, ears swept back, tail streaming behind, happy face. Six-frame gallop cycle: gathered, pushing off, stretched in the air, front paws landing, gathered again, frame 6 loops seamlessly back to frame 1. Feet that touch the ground are on the baseline.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 31. 击掌 → `high_five.png`（4 帧）

```
请参考附图中的这只猫（保持完全相同的长相、比例、花纹和围巾），生成一张图片：

"Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, standing up on its hind legs and raising one front paw forward and up for a high five with a friend in front of it (nothing is drawn there), big happy smile. Frame 1: standing on four paws, looking forward. Frame 2: rising onto its hind legs. Frame 3: one front paw raised forward. Frame 4: paw at its highest, pad facing forward (to the right), held there. No sparkles or other effects in the picture; only this one character.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```
