# 小橘序列帧生图提示词

给生图工具用的提示词，以及出图规格。按这个规格出的图放进 `lanpet/sprites/` 就能被程序直接播放。

---

## 一、出图规格（每张都要遵守）

| 项目 | 要求 |
|---|---|
| 格式 | 每个动作一张**横向长条图**（sprite strip），N 帧从左到右等宽排列 |
| 单帧尺寸 | 512 × 512 像素（整条图宽 = 512 × 帧数） |
| 背景 | **透明 PNG**；工具做不到透明时，用**纯绿色 #00FF00** 纯色背景，不要渐变、不要地面、不要投影（程序会自己去背景、画影子） |
| 朝向 | 侧面动作一律**朝右**（程序会镜像出朝左） |
| 位置 | 小猫水平居中，**脚底统一在离图片底边约 32 像素的同一条线上**；每帧的角色大小一致，不能忽大忽小 |
| 留白 | 跳跃、挥爪、冒符号的帧要在头顶留出空间，不要贴边或被裁掉 |
| 一致性 | 所有帧必须是**同一只猫**：同样的花纹位置、同样的围巾、同样的比例 |

**强烈建议的顺序**：先生成一张"角色设定图"（下面第三节），满意后把它作为**角色参考图/垫图**，再去生成每个动作。这样各动作之间的长相才能一致。

---

## 二、角色描述（每条提示词都要带上）

**中文**

> 小橘：Q版日系卡通幼猫，治愈可爱。大头小身，头部约占身高的55%，脸颊饱满、头部上窄下宽；短小圆润的四肢和猫爪，没有关节感。奶油白色的身体、肚皮、口鼻和爪子；头顶、耳朵外侧、背部是暖橘色虎斑斑块，额头有三道长短不一的橘色条纹，脸颊两侧各有一两道短条纹；尾巴蓬松、橘色带不规则深橘色环纹，尾尖深橘色。耳朵是柔和的圆角三角形，耳内蜜桃粉色。大而圆的深棕黑色眼睛，位置偏低，每只眼睛两个白色高光；很小的粉色鼻子，"ω"形小嘴；低饱和度蜜桃色腮红。脖子上系一条棕红色三角小围巾，围巾正中有一个白色小爪印。深棕色圆润描边，线宽均匀适中，圆角线头；平涂上色，最多一层很淡的阴影，无渐变、无纹理、无写实质感。

**English**

> "Xiaoju", a chibi Japanese-style kawaii kitten, warm and healing. Big head and small body, head about 55% of total height, full chubby cheeks, head narrower at the top and wider at the cheeks; short round stubby legs and soft paws, no visible joints. Cream-white body, belly, muzzle and paws; warm orange tabby patches on the top of the head, outer ears and back; three uneven orange stripes on the forehead, one or two short stripes on each cheek; fluffy orange tail with irregular darker orange rings and a darker tip. Soft rounded triangular ears with peach-pink insides. Large round dark brown-black eyes placed low on the face, two white highlights in each eye; tiny pink nose, small "ω" mouth; soft low-saturation peach blush. A small reddish-brown triangular neckerchief with a white paw print in the middle. Clean rounded dark brown outlines of even medium width, flat colors with at most one very soft shade, no gradients, no texture, not realistic.

**通用负面提示词（工具支持的话加上）**

> realistic, 3D render, photo, gradient background, ground, cast shadow, text, watermark, signature, multiple different cats, inconsistent markings, extra limbs, cropped head, cropped tail, blurry, thick heavy shading

---

## 三、先生成：角色设定图

> [角色描述]，character design sheet / turnaround: front view sitting, side view standing facing right, back view, on a plain #00FF00 green background, same character in all views, consistent markings and neckerchief, evenly spaced, full body, no text

确定这张满意后，后面每条提示词都把它作为参考图。

---

## 四、各动作提示词

每条的写法是：**[角色描述] + 动作描述 + 出图规格句**。

出图规格句（每条末尾都加）：

> sprite sheet, N frames in a single horizontal row, each frame 512x512, same character size in every frame, feet on the same baseline, centered, plain #00FF00 green background (or transparent), no ground, no shadow, no text, smooth animation sequence

下表中"帧数"就是 N，"逐帧说明"可以直接接在动作描述后面。

### 1. 基础动作（必须）

| 文件名 | 帧数 | 动作描述 | 逐帧说明 |
|---|---|---|---|
| `idle_sit.png` | 4 | front view, sitting calmly facing the viewer, gentle breathing idle loop, tail slowly swaying | 1 正常坐姿；2 身体微微鼓起（吸气）尾巴偏左；3 正常，眼睛闭上（眨眼）；4 身体微微收（呼气）尾巴偏右 |
| `walk.png` | 8 | side view walking to the right, natural cat walk cycle, legs alternating, body gently bobbing, tail up with a soft S-curve | 标准四足行走循环 8 帧，对角腿交替，头和尾巴随步伐轻微起伏，第 8 帧能无缝接回第 1 帧 |
| `walk_note.png` | 8 | same walk cycle to the right, holding a small folded paper note in its mouth | 与 walk 完全相同的步伐，只是嘴里叼着一张小纸条 |
| `sleep.png` | 4 | curled up sleeping in a loaf, tail wrapped around the body, head resting on front paws, eyes closed peacefully | 身体随呼吸缓慢起伏的循环：1 正常；2 微鼓；3 最鼓；4 微鼓 |

### 2. 闲时动作

| 文件名 | 帧数 | 动作描述 | 逐帧说明 |
|---|---|---|---|
| `look_around.png` | 6 | front view sitting, curiously looking left and right | 1 看正前方；2 头转向左；3 看左边；4 回正；5 头转向右；6 看右边 |
| `groom.png` | 6 | front view sitting, washing its face with a curved front paw, eyes closed, tiny tongue | 1 抬起一只前爪；2 爪子贴到嘴边舔；3 爪子擦过脸颊；4 再舔一下；5 擦到耳朵；6 放下爪子 |
| `stretch.png` | 6 | side view to the right, big cat stretch, front legs reaching forward, head low, back curved, rear end up | 1 站立；2 前爪向前伸出；3 胸口压低屁股翘起；4 最大伸展（眯眼张嘴）；5 回收；6 站立 |
| `yawn.png` | 5 | front view sitting, big sleepy yawn | 1 坐着犯困；2 张嘴眯眼；3 大张嘴、头上仰、耳朵后压；4 合嘴；5 迷糊地眨眼 |
| `love.png` | 4 | front view sitting, affectionate and happy, eyes closed in a smile, head tilted, a small pink heart floating above | 1 歪头闭眼笑；2 爱心出现；3 爱心上浮变大；4 爱心淡出 |

### 3. 互动和表情

| 文件名 | 帧数 | 动作描述 | 逐帧说明 |
|---|---|---|---|
| `happy.png` | 4 | front view, very happy, eyes ^ ^ closed in a smile, mouth open, little hop, yellow sparkle lines near the head | 1 下蹲；2 跳起离地；3 最高点（闪光线）；4 落回 |
| `curious.png` | 3 | front view sitting, head tilted with curiosity, a brown question mark "?" above the head | 1 正常；2 歪头，问号出现；3 歪头更明显 |
| `surprised.png` | 3 | front view, startled, eyes wide open as white circles with small pupils, ears up, a red exclamation mark "!" above | 1 正常；2 身体一下拉长、眼睛瞪大、感叹号出现；3 稍微回落 |
| `wave.png` | 4 | front view sitting, waving hello with one round paw raised beside the face, smiling | 爪子在脸旁左右摆动的循环：1 爪子偏左；2 正中；3 偏右；4 正中 |
| `knock.png` | 4 | side view facing right, standing on hind legs slightly, tapping on an invisible door with one front paw | 1 抬爪；2 爪子向前敲；3 收回；4 再敲一下 |

### 4. 物理动作

| 文件名 | 帧数 | 动作描述 | 逐帧说明 |
|---|---|---|---|
| `jump.png` | 5 | side view facing right, jumping | 1 压低身体蓄力；2 后腿蹬直起跳；3 空中收腿；4 空中舒展准备落地；5 落地压扁 |
| `fall.png` | 2 | side view facing right, falling through the air, body slightly stretched, ears and tail blown upward, surprised face | 两帧交替：耳朵和尾巴轻微抖动 |
| `land.png` | 3 | side view facing right, landing | 1 刚触地身体压扁；2 回弹略拉长；3 恢复站立 |
| `dangle.png` | 4 | being held up by the scruff of its neck, hanging down by gravity, legs dangling limply, tail hanging and swinging, ears slightly back, puzzled face, no hand visible | 身体轻轻左右晃动的循环，腿和尾巴有跟随的延迟 |

---

## 五、交付方式

把生成的长条图按上面的文件名放到 `lanpet/sprites/` 文件夹，例如：

```
lanpet/sprites/idle_sit.png   （4 帧，2048×512）
lanpet/sprites/walk.png       （8 帧，4096×512）
...
```

- 帧数和表格不一样也没关系，在文件名后面写上帧数即可，例如 `walk_6.png`，程序会按 6 帧切。
- 如果工具只能一张一张单独出帧，就放进同名文件夹：`lanpet/sprites/walk/01.png, 02.png ...`
- 先做"基础动作"那 4 个就能跑起来；其余动作缺失时，程序暂时用相近的动作代替。
