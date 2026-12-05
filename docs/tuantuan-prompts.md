# 团团（小熊猫）生图提示词（可直接复制）

每个代码框就是一条完整的消息，整段复制发给生图工具即可。

## 角色设定

- **名字**：团团，一只原创的 Q 版小熊猫，温柔、好奇，有点笨手笨脚。
- **毛色**：深一点的栗红色（比小橘的橘色更红更暗）的头和后背；白色的"面具"：白嘴、白脸颊、眼睛上方两块白眉、耳朵白边；从眼睛到嘴角各有一道红褐色"泪痕"；深巧克力色的四肢和肚子；大蓬松尾巴上红色和浅棕色相间的环纹，尾尖深色。
- **标志**：大环纹尾巴、白脸面具和泪痕、芥末黄的小针织围巾。
- **和另外三只的区别**：
  - 坐着时用大尾巴把脚圈起来，"撒娇"抱着自己的尾巴，"睡觉"拿尾巴当被子盖着。
  - "惊讶"是小熊猫最有名的姿势：突然后腿站起、两只前爪高高举起，假装自己很大。
  - 走路是慢悠悠的踱步，帧率调低到 10。
  - 文件名和其他宠物一致，程序不用改。
- **不要用绿色**：背景是纯绿色用来抠图，角色身上的绿色（比如竹叶装饰）会被一起抠掉，所以围巾用芥末黄，提示词里也禁止了绿色。
- **比例和规格**：和小橘一样（头约占身高 55%，每帧 512×512，脚底离底边约 32 像素）；尾巴大，要完整留在画面里。

## 使用方法

1. **先发第 0 条**生成角色设定图，多试几次直到满意。
2. 之后每一条都要**附上这张设定图**一起发，保证每个动作都是同一只小熊猫。
3. 一次只发一条、只要一张图。
4. 工具有"负面提示词"输入框的话，把下面这段填进去：

```
realistic, 3D render, photo, gradient background, ground, cast shadow, text, watermark, signature, multiple different animals, raccoon, fox, giant panda, black and white panda, orange cat, green clothes, green leaves, plants, inconsistent tail rings, missing face mask, missing scarf, extra limbs, cropped head, cropped tail, blurry, thick heavy shading
```

5. 生成的图按每条标题里的文件名保存，放到 `lanpet/sprites/tuantuan/` 文件夹（团团已内置；给新角色用时换成自己的文件夹）（里面已经有 `pet.json`）。实际帧数和要求不一样时，在文件名里写上帧数，例如 `walk_6.png`。设定图存成 `reference.png` 放在同一个文件夹（程序不会读它）。
6. **前 8 个必需动作做完就能用**：运行 `build\lanpet.exe --check-pet sprites\tuantuan --render-sheet check.png` 检查。全部做完后告诉我，检查没问题就把团团放进内置宠物。

**检查要点**：每帧是不是同一只小熊猫（白脸面具、泪痕、尾巴环数、黄围巾一致）；角色大小是否一致；脚底是否在同一高度；侧面动作是否朝右；尾巴有没有被画面切掉；颜色别画成橘猫那样的橘色；身上不能有绿色。

---

## 0. 角色设定图（最先做）

```
请生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Character design sheet / turnaround: front view sitting with the tail around the feet, side view standing facing right with the tail held out behind, back view showing the tail rings, on a plain #00FF00 green background, same character in all views, consistent face mask, tear marks, tail rings and scarf, evenly spaced, full body, no text.
```

---

## 必需动作（先做这 8 个，做完就能在程序里使用）

### 1. 坐着待机 → `idle_sit.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view, sitting facing the viewer, the big ringed tail curled around its front feet, gentle idle loop. Frame 1: normal sitting pose. Frame 2: body slightly puffed (breathing in), tail tip lifting a little. Frame 3: normal pose with eyes closed (blink). Frame 4: ears twitching, tail tip curling back down.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 2. 走路 → `walk.png`（8 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view ambling to the right on all fours, relaxed red panda walk, legs alternating, the big ringed tail held out horizontally behind and swaying gently. Standard four-legged walk cycle in 8 frames, diagonal legs alternate, head bobs slightly and the tail sways with a small delay, frame 8 loops seamlessly back to frame 1.

Sprite sheet, 8 frames in a single horizontal row, each frame 512x512 (whole image 4096x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 3. 跳跃 → `jump.png`（5 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, jumping. Frame 1: crouching low to gather power. Frame 2: hind legs pushing off, body stretching up. Frame 3: in the air with legs tucked, tail streaming behind. Frame 4: in the air, legs extending to land. Frame 5: landing with body squashed.

Sprite sheet, 5 frames in a single horizontal row, each frame 512x512 (whole image 2560x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 4. 下落 → `fall.png`（2 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, falling through the air, legs spread, ears and the fluffy tail blown upward, surprised face. Two alternating frames: ears and tail flutter slightly.

Sprite sheet, 2 frames in a single horizontal row, each frame 512x512 (whole image 1024x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 5. 落地 → `land.png`（3 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, landing on the ground on all four paws. Frame 1: just touched down, body squashed, tail bouncing. Frame 2: bouncing back, slightly stretched. Frame 3: back to normal standing.

Sprite sheet, 3 frames in a single horizontal row, each frame 512x512 (whole image 1536x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 6. 被拎起 → `dangle.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view, being held up by the scruff of its neck, hanging down by gravity, legs dangling limply, the big tail hanging and swaying, ears slightly back, a puzzled face, no hand or person visible. Gentle swinging loop left and right, legs and tail follow with a slight delay.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 7. 敲门 → `knock.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, standing up on its hind legs and knocking on an invisible door in front of it with one front paw, tail balancing behind. Frame 1: raising the paw. Frame 2: paw tapping forward. Frame 3: paw pulled back. Frame 4: tapping forward again.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 8. 开心 → `happy.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view, very happy: eyes closed in ^ ^ smiling shape, mouth open, a little hop with the tail fluffed up big, short yellow sparkle lines near the head. Frame 1: crouching slightly. Frame 2: hopping off the ground. Frame 3: highest point with sparkle lines, tail fluffed. Frame 4: landing back down.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 推荐：穿梭、纸条和传文件

### 9. 叼纸条走路 → `walk_note.png`（8 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view ambling to the right with exactly the same walk cycle, holding a small folded white paper note in its mouth. Same 8-frame walk cycle as a normal walk, the note stays in the mouth and bobs with the head, frame 8 loops back to frame 1.

Sprite sheet, 8 frames in a single horizontal row, each frame 512x512 (whole image 4096x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 10. 叼包裹走路 → `walk_parcel.png`（8 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view ambling to the right with exactly the same walk cycle, carrying a small brown cardboard parcel tied with string in its mouth. Same 8-frame walk cycle as a normal walk, the parcel stays in the mouth and bobs with the head, frame 8 loops back to frame 1.

Sprite sheet, 8 frames in a single horizontal row, each frame 512x512 (whole image 4096x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 11. 探头 → `peek.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, crouching low with the body stretched forward and the head poking forward curiously, as if peeking around a corner; ears forward, big curious eyes, tail low behind. Frame 1: head starting to poke forward. Frame 2: head stretched forward, looking. Frame 3: same, eyes blink. Frame 4: same, one ear twitches.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 12. 贴便签 → `stick_note.png`（5 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, standing up on its hind legs and pressing a small yellow sticky note onto an invisible wall in front of it with both front paws. Frame 1: standing, holding the yellow note in its mouth. Frame 2: rising on hind legs, taking the note in its front paws. Frame 3: stretching up and pressing the note forward and up. Frame 4: patting the note flat with one paw. Frame 5: back on four paws, looking up at it proudly.

Sprite sheet, 5 frames in a single horizontal row, each frame 512x512 (whole image 2560x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 推荐：坐下、起身和被撸

### 13. 坐下 → `sit_down.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

The red panda stops walking and sits down, turning from a side view (facing right) to a front view facing the viewer. Frame 1: side view facing right, standing still at the end of a step (same pose as the first frame of walking). Frame 2: hind legs bending, hips lowering, body starting to turn towards the viewer. Frame 3: hips almost down, three-quarter view. Frame 4: sitting, front view facing the viewer, tail curled around the feet, exactly the same pose as the normal sitting idle.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 14. 起身 → `stand_up.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

The red panda gets up from sitting and turns to walk away to the right: from a front view to a side view facing right. Frame 1: sitting, front view facing the viewer (same as the normal sitting idle). Frame 2: lifting its hips, body starting to turn right. Frame 3: standing up, three-quarter view. Frame 4: side view facing right, standing and ready to walk (same pose as the first frame of walking).

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 15. 被撸 → `petted.png`（6 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, being stroked on the head by an invisible hand: eyes closed in bliss, head pushing up into the hand, ears relaxed, cheeks a little more blushed, hugging its own fluffy tail, one or two tiny pink hearts. Gentle loop: Frame 1: eyes closed, head tilted left. Frame 2: head pushing up. Frame 3: head tilted right. Frame 4: head pushing up, a tiny heart appears. Frame 5: head tilted left, heart floats up. Frame 6: head back to center, heart fades.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 推荐：闲时动作

### 16. 睡觉 → `sleep.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, curled up asleep with the big ringed tail wrapped over its body and face like a blanket, only the white-tipped ears and closed eyes peeking out. Slow breathing loop: Frame 1: normal. Frame 2: body slightly puffed. Frame 3: body most puffed. Frame 4: body slightly puffed.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 17. 东张西望 → `look_around.png`（6 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, curiously looking left and right. Frame 1: looking straight ahead. Frame 2: head turning to the left. Frame 3: looking left. Frame 4: back to center. Frame 5: head turning to the right. Frame 6: looking right.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 18. 洗脸 → `groom.png`（6 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, washing its face with one front paw, eyes closed, tiny pink tongue. Frame 1: lifting one front paw. Frame 2: licking the paw. Frame 3: paw wiping over the cheek and tear mark. Frame 4: licking again. Frame 5: paw wiping over the ear. Frame 6: putting the paw down.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 19. 伸懒腰 → `stretch.png`（6 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, big stretch: front legs reaching forward, chest low, rear end raised, tail straight up. Frame 1: standing. Frame 2: front paws reaching forward. Frame 3: chest lowered, rear raised. Frame 4: full stretch, eyes squinting, mouth open. Frame 5: coming back up. Frame 6: standing.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 20. 打哈欠 → `yawn.png`（5 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, big sleepy yawn. Frame 1: sitting, drowsy. Frame 2: mouth opening, eyes squinting. Frame 3: mouth wide open, head tilted up, ears back. Frame 4: mouth closing. Frame 5: sleepy blink.

Sprite sheet, 5 frames in a single horizontal row, each frame 512x512 (whole image 2560x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 21. 撒娇 → `love.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, hugging its own big fluffy tail to its chest, eyes closed in a smile, a small pink heart floating above the head. Frame 1: hugging the tail, smiling with closed eyes. Frame 2: a small heart appears. Frame 3: the heart floats up and grows. Frame 4: the heart fades out.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 推荐：表情

### 22. 好奇 → `curious.png`（3 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, head tilted with curiosity, ears forward, a brown question mark "?" above the head. Frame 1: normal. Frame 2: head tilts, question mark appears. Frame 3: head tilted more.

Sprite sheet, 3 frames in a single horizontal row, each frame 512x512 (whole image 1536x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 23. 惊讶（举手） → `surprised.png`（3 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view, the famous startled red panda pose: suddenly standing up tall on its hind legs with both front paws raised wide above the head to look big, eyes wide open as white circles with small dark pupils, tail fluffed, a red exclamation mark "!" above the head. Frame 1: sitting normally. Frame 2: springing up onto hind legs, paws thrown up wide, exclamation mark appears. Frame 3: holding the pose, paws up, slightly wobbling.

Sprite sheet, 3 frames in a single horizontal row, each frame 512x512 (whole image 1536x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 24. 打招呼 → `wave.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, waving hello with one round paw raised beside the face, smiling. Waving loop: Frame 1: paw tilted left. Frame 2: paw in the middle. Frame 3: paw tilted right. Frame 4: paw in the middle.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 可选：玩耍和情绪

### 25. 委屈 → `sad.png`（3 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Front view sitting, sad and disappointed: ears drooping to the sides, eyes looking down and a little watery, small frown, the tail lying flat on the ground. Frame 1: sitting, ears starting to droop. Frame 2: ears fully down, eyes watery with a small tear sparkle. Frame 3: a small sigh, shoulders slumped.

Sprite sheet, 3 frames in a single horizontal row, each frame 512x512 (whole image 1536x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 26. 打滚 → `roll.png`（6 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view, rolling over playfully while hugging its tail. Frame 1: lying on its side, facing right. Frame 2: rolling onto its back, paws hugging the tail. Frame 3: on its back, dark belly up, wiggling happily. Frame 4: rolling further over. Frame 5: back on its belly. Frame 6: sitting up with a happy face.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 27. 扑 → `pounce.png`（6 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, a playful bouncy pounce at something on the ground ahead of it. Frame 1: crouched low, eyes fixed forward, tail swishing. Frame 2: rear end wiggling. Frame 3: bunching up to leap. Frame 4: leaping forward. Frame 5: in the air, front paws reaching forward. Frame 6: landing with both front paws pressed down on the target.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

---

## 第三批：和别的宠物一起玩（可选）

### 28. 蹭蹭 → `nuzzle.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, leaning forward with the neck stretched out, gently nuzzling something just in front of its nose (nothing is drawn there), eyes closed happily, a soft smile; the tip of the nose is the front-most point. Frame 1: leaning forward, nose reaching out. Frame 2: nose rubbing up a little, head tilted. Frame 3: nose rubbing down, eyes closed in a happy curve. Frame 4: back to frame 1, ears relaxed. No hearts or other effects in the picture; only this one character.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 29. 邀玩 → `play_bow.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, a play bow inviting a friend to play: front legs and chest pressed low to the ground, rear end raised high, tail up and wagging, happy open mouth, eyes bright. Frame 1: dropping into the play bow. Frame 2: full play bow, tail to the left. Frame 3: same, a little bounce, tail to the right. Frame 4: same as frame 2. Only this one character.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 30. 快跑 → `run.png`（6 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view running fast to the right, playful chase: a bounding gallop, longer strides than walking, body stretched out, ears swept back, tail streaming behind, happy face. Six-frame gallop cycle: gathered, pushing off, stretched in the air, front paws landing, gathered again, frame 6 loops seamlessly back to frame 1. Feet that touch the ground are on the baseline.

Sprite sheet, 6 frames in a single horizontal row, each frame 512x512 (whole image 3072x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```

### 31. 击掌 → `high_five.png`（4 帧）

```
请参考附图中的这只小熊猫（保持完全相同的长相、比例、毛色、白脸面具、泪痕、尾巴环纹和黄色围巾），生成一张图片：

"Tuantuan", an original chibi kawaii red panda, gentle, curious and a little clumsy. Big head and small body, head about 55% of total height, round chubby cheeks; short stubby legs, soft round paws, no visible joints. Fur colors: deep rusty chestnut red (about #B5472A, darker and redder than orange) on the head, back and outer ears; a white face mask (about #FFF8F0): white muzzle, white cheeks, white eyebrow patches above the eyes and white edges on the ears; a reddish-brown "tear mark" stripe running from each eye down to the corner of the mouth; dark chocolate brown (about #3E2A22) legs, paws and belly; a big fluffy tail almost as long as the body with alternating rusty red and light tan rings (about six rings) and a dark tip. Rounded triangular ears with white fluffy edges and dark insides. Large round dark eyes with two white highlights each; small black nose; tiny "ω" mouth; soft low-saturation peach blush. Accessory: a small mustard-yellow knitted scarf around the neck with two short ends. Absolutely no green anywhere on the character. Clean rounded dark brown outlines of even medium width (visible against the dark brown legs), flat colors with at most one very soft shade, no gradients, no texture, not realistic.

Side view facing right, standing up on its hind legs and raising one front paw forward and up for a high five with a friend in front of it (nothing is drawn there), big happy smile. Frame 1: standing on four paws, looking forward. Frame 2: rising onto its hind legs. Frame 3: one front paw raised forward. Frame 4: paw at its highest, pad facing forward (to the right), held there. No sparkles or other effects in the picture; only this one character.

Sprite sheet, 4 frames in a single horizontal row, each frame 512x512 (whole image 2048x512), same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, leave room above the head and keep the whole fluffy tail inside the frame, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence.
```
