# 芋圆 · 写实小猫设定

芋圆（`yuyuan`）是只慢吞吞的蓝灰小猫。它走几步就停下来瞧一眼，坐下时把两只前爪拢在一起，粗尾巴往身边一收。

| 项目 | 设定 |
|---|---|
| 画风 | 写实柔光。保留短毛质感、自然猫眼和厚实的体积。 |
| 外形 | 借鉴英短蓝猫的圆脸、小耳朵和密短毛。肚子圆，尾巴粗，眼睛是琥珀色。 |
| 明暗 | 蓝灰毛、下巴略浅。用柔光区分脸颊、胸口和身体，毛发边缘保留细节。 |
| 动作小样 | 慢步时身子轻轻晃动，抬脚和落脚清楚。敲门只抬一爪。捧壶用双前爪，后腿和坐姿稳住身体。 |
| 画格 | 动作目标为每帧 512×512，着地线 y=480，侧面朝右。以同一头部尺度校准坐姿和侧身，走路尾巴与前伸的爪子留在画格内。 |
| 预览 | 上排正面、下排侧面。按同一倍率放入 150 像素的深浅色格，圆肚、厚脸颊和脚掌仍可辨认。 |

![芋圆三视图、表情和动作小样](../sprites/yuyuan/reference.png)

![150 像素深浅底预览](yuyuan-preview.png)

## 角色设定图提示词

```text
Use case: photorealistic-natural. Create an original photorealistic animal mascot model sheet for a desktop pet called Yuyuan. A very chubby round-shaped young blue-gray British-shorthair-type domestic kitten with plush dense velvet short fur, a broad rounded forehead and very full cheeks, modest small softly triangular ears with taupe gray inner fur, two natural warm amber eyes with softly rounded black pupils, a small slate pink-brown nose, a subtly paler gray chin and muzzle. Low very round softly hanging belly, visibly chubby rounded torso and haunches, normal but short-looking sturdy kitten legs with all paws visible, one thick velvety tapering gray tail with slightly deeper gray round tip. Cute real kitten proportions and believable anatomy, gentle calm attentive face, real not cartoon eyes, fine restrained gray whiskers. Slate blue-gray fur with soft warm reflected light at edges so it reads on a dark desktop, broad subtle fur shading, low texture noise and physically plausible frosted fur strands, no hard contrast or gleaming outlines. High-quality lifelike photographic cutouts of the SAME kitten in all panels, gentle large softbox light and clean sharp silhouettes. Fur, muzzle, eye color, and proportions exactly match in every pose. No collar or accessories. A landscape sheet divided by invisible wide alpha gutters into exactly 3 columns and 3 rows, nine separate cutouts and generous margins. Top row: seated FRONT whole body, standing quadruped in strict SIDE profile facing RIGHT, seated BACK whole body with visible tail. Equal apparent head size, aligned feet, one tail and four anatomically connected limbs each including natural occlusions. Middle row: three isolated smaller whole heads with ears fully visible: alert relaxed, slightly curious glance and tilt, content with softly closed eyes. Bottom row: three complete consistent body poses, all strict right profile: slow rolling fat-kitten walk with natural fore and hind paw positions; single near paw raised forward to knock with all remaining three paws bearing weight and no door; sits securely on its hindquarters, hugging one small matte round teal watering can with BOTH individually discernible front paws from both sides, the can between paws just in front of chest, dark rim and long small spout to right, no water. Keep facial anatomy extra cute through plush cheeks, small ears and natural warmth, keep real photo fur and eyes. Genuine transparent alpha outside each cutout, no surfaces, no floor, no ground lines, no cast shadows, no grids, no words, no graphics, no added props except the one can.
```

## 透明边缘清理提示词

```text
Use case: background-extraction. Edit this exact nine-figure realistic chubby blue-gray kitten sprite sheet only to remove the veil of low and medium opacity gray background showing BETWEEN the figures and underneath the paws. Deliver actual transparent PNG alpha, absolutely zero opacity in all wide spaces between the nine shapes, beneath the paws and around the sheet margins. Carefully preserve the real blue-gray kitten fur contour and fine hairs but keep the edge clean and the transparent fur fringe extremely narrow. Keep all nine existing individual kitten poses, every original detail, position, scale, amber eyes, exact body posture, same right-facing views, the same watering can, natural opaque internal fur and colors. Do not add or change any cat anatomy or paws. Remove all ghost haze, pale or gray semi-transparent rectangles, cast shadows, blur, floor, backdrop and soft cloud edges outside of each little kitten cutout. Keep 3 rows and 3 columns. Pure alpha, no solid checkerboard or background color.
```
