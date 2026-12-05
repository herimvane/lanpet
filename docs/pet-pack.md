# 宠物包格式

一只宠物 = 一个文件夹：每个动作一张横向长条 PNG，外加一个 `pet.json` 说明文件。

设计新宠物（画风、大小、每个动作要表达什么、验收）见 [pet-design.md](pet-design.md)，这里只讲文件格式。

```
huituanzi/
├── pet.json
├── idle_sit.png      4 帧，2048×512
├── walk.png          8 帧，4096×512
├── walk_6.png        帧数和默认不同时写进文件名
└── reference.png     角色设定图（可选，程序不读）
```

## 放在哪里

| 位置 | 说明 |
|---|---|
| 程序目录 `sprites/<id>/` | 内置宠物，随发布包分发（默认的小橘在 `sprites/xiaoju/`） |
| 设置目录 `pets/<id>/` | 自己添加的宠物。Windows 是 `%APPDATA%\lanpet\pets\`，Linux 是 `~/.config/lanpet/pets/`。在"换个宠物…"窗口点"打开宠物文件夹"可直接打开 |

两处有同一个 id 时，用内置的那个。

## 出图规格

- 每帧正方形，建议 512×512；多帧从左到右排成一张长条。
- 透明背景（或纯绿 `#00FF00`，程序会抠掉）。
- 所有动作的脚底在同一条水平线上（512 帧里默认离顶部 480 像素）。
- 侧面动作朝右画，程序会自动镜像成朝左。
- 角色身上不要用纯绿色（如竹叶、绿衣服）：绿色背景抠图时会把它一起抠掉。

## 动作

**必需（8 个）**：缺任何一个，宠物都不能使用。

| 文件名 | 动作 | 默认帧数 |
|---|---|---|
| idle_sit | 坐着（待机） | 4 |
| walk | 走路（朝右） | 8 |
| jump | 起跳（第 2、3 帧用作上升、下落） | 5 |
| fall | 下落 | 2 |
| land | 落地 | 3 |
| dangle | 被拎起来 | 4 |
| knock | 敲门（朝右） | 4 |
| happy | 开心 | 4 |

**推荐**：缺了会用相近的动作代替。

sit_down、stand_up、sleep、yawn、groom、stretch、look_around、love、petted、peek、stick_note、walk_note（叼纸条走）、walk_parcel（叼包裹走）、wave、curious、surprised

**可选**：sad、roll、pounce

**互动（可选）**：nuzzle（蹭蹭）、play_bow（邀玩）、run（快跑）、high_five（击掌），和别的宠物一起玩时用；缺了分别用 peek、pounce 第一帧、加快的 walk、knock 代替。

**花园（可选，目前不用）**：water（浇花）、harvest（收获花果）、sniff（嗅一嗅）是给窗口花园做的动作。花园已在 1.1 移除，程序不再播放这三个动作；宠物包里有也没关系，检查时照常列出。

生图提示词：小橘见 [xiaoju-prompts.md](xiaoju-prompts.md)，柴犬豆包（已内置）见 [doubao-prompts.md](doubao-prompts.md)，小熊猫团团（已内置）见 [tuantuan-prompts.md](tuantuan-prompts.md)（这三份由 `tools/gen_prompts_*.py` 生成），小白虎虎子（已内置，重新设计过）见 [huzi-prompts.md](huzi-prompts.md)（另有[设定说明](huzi-style.md)；旧版虎子的生成脚本改名为 `tools/gen_prompts_huzi_v1.py`），半垂耳幼兔栗耳（已内置）见 [lier-prompts.md](lier-prompts.md)，小水獭阿沫（已内置）见 [amo-prompts.md](amo-prompts.md)，小松鼠绒栗（已内置）见 [rongli-prompts.md](rongli-prompts.md)，大熊猫幼崽竹糯（已内置）见 [zhunuo-prompts.md](zhunuo-prompts.md)，小黑猫夜豆（已内置）见 [yedou-prompts.md](yedou-prompts.md)，小赤狐橘尾（已内置）见 [juwei-prompts.md](juwei-prompts.md)（另有[设定说明](juwei-style.md)），小绵羊绵卷（已内置）见 [mianjuan-prompts.md](mianjuan-prompts.md)（另有[设定说明](mianjuan-style.md)），小棕熊栗墩（已内置）见 [lidun-prompts.md](lidun-prompts.md)（另有[设定说明](lidun-style.md)），细长腿小黑狗榛粒（已内置）见 [zhenli-prompts.md](zhenli-prompts.md)（另有[设定说明](zhenli-style.md)），小雪貂苔团（已内置）见 [taituan-prompts.md](taituan-prompts.md)（另有[设定说明](taituan-style.md)），写实画风的蓝灰小猫芋圆和奶油金小狗麦饼（已内置）见 [yuyuan-prompts.md](yuyuan-prompts.md)、[maibing-prompts.md](maibing-prompts.md)（各有设定说明）（这十三份按设计规范手写，新角色建议照它们改写；虎子、阿沫、绒栗和竹糯的提示词用英文、按格子出图再拼成长条）。

## pet.json

```json
{
    "format": 1,
    "id": "huituanzi",
    "name": "灰团子",
    "author": "你的名字",
    "version": "1.0",
    "description": "一句话介绍，显示在换宠物窗口里。",
    "frame": { "size": 512, "feet": 480, "scruff": 75, "halfWidth": 175 },
    "actions": { "walk": { "fps": 9 }, "sleep": { "fps": 1.2 } },
    "fallbacks": { "pounce": ["happy"] },
    "anchors": { "nose": [462, 347], "paw": [422, 312] },
    "avatar": "idle_sit"
}
```

| 字段 | 说明 |
|---|---|
| id | 字母、数字、`_ . -`，最长 40 个字符；不写就用文件夹名。以后在电脑之间同步宠物时用它识别 |
| name | 显示名，最长 24 个字符 |
| frame.size | 帧的边长（像素） |
| frame.feet | 脚底线离帧顶部的距离 |
| frame.scruff | 被拎起来时，手抓的位置离帧顶部的距离 |
| frame.halfWidth | 角色身体的半宽，用来判断走到屏幕边缘 |
| actions.*.fps | 某个动作的帧率（默认值见程序，走路约 11） |
| fallbacks | 某个动作缺图时依次尝试的替代动作 |
| avatar | 头像和缩略图用哪个动作的第一帧 |
| pixelArt | `true`：像素风。缩放用最近邻、按整数倍放大，屏幕上的大小就近取整 |
| pixelGrid | 像素风每帧的格数（边长），默认 64；必须能整除 frame.size |
| anchors.nose | 蹭蹭时鼻尖的位置 `[x, y]`（帧里的像素，朝右），蹭的那只靠它把脸贴到对方脸颊上 |
| anchors.cheek / anchors.cheekLeft | 正面坐着时画面右侧 / 左侧脸颊外侧的位置（被蹭的地方），照画面上看到的坐标写；一般不用写，程序从 idle_sit 里量 |
| anchors.paw | 击掌时举起的爪子的位置 `[x, y]`，两只宠物靠它爪子对爪子 |
| anchors.spout | 浇花动作（water）里洒水壶壶嘴尖的位置 `[x, y]`（花园已移除，目前不用） |
| anchors.hold | 收获动作（harvest）最后一帧两只前爪之间的位置 `[x, y]`（花园已移除，目前不用） |

除 `name` 外都可以省略。`anchors` 省略时程序从图里量（见 [pet-design.md](pet-design.md) 4.6），新宠物建议写上。

## 在电脑之间同步

宠物包有一个"指纹"：所有文件（序列帧和 pet.json，不含 reference / check / preview 开头的图）的 SHA-256 汇总。宠物交接时带上宠物包的 id 和指纹；接收方没有完全相同的包，就从交出宠物的电脑拉取，存进设置目录的 `pets/.synced/`。所以改了图片或 pet.json，指纹就变了，别的电脑会重新拉取新版本。

同步只在同一小组的电脑之间进行，限制：只收 `*.png` 和 `pet.json`，单个文件 ≤ 20 MB，总共 ≤ 64 MB，最多 80 个文件。宠物包做得太大（建议 40 MB 以内）会同步失败。

## 检查

```powershell
lanpet.exe --check-pet 文件夹路径 --render-sheet 对照图.png
```

会列出每个动作的帧数、帧尺寸和脚底偏差（偏离基准线超过帧高的 1/25 会警告），缺少的必需、推荐、可选动作，接触点的位置和来源，最后给出"可以使用"或"还不能使用"。`--render-sheet` 把所有动作画在一张深色背景的对照图上，带脚底基准线、头顶标记，nuzzle 和 high_five 两格用绿色十字标出接触点。

## 改色生成变体

```powershell
python tools/recolor_pet.py sprites/xiaoju sprites-extra/huituanzi --id huituanzi --name 灰团子
```

把橘色毛变灰、红领巾变蓝，用来快速得到第二只宠物做测试，或作为正式变体的起点。需要 Pillow 和 numpy。
