"""Writes docs/doubao-prompts.md: image-generation prompts for "豆包", a chibi black-and-tan
Shiba Inu puppy, one prompt per action strip of the pet pack (see docs/pet-pack.md).

    python tools/gen_prompts_doubao.py docs/doubao-prompts.md
"""
import sys

out = sys.argv[1]

CHAR = ('"Doubao", an original chibi kawaii black-and-tan Shiba Inu puppy, cheerful and a little goofy. '
        'Big head and small body, head about 55% of total height, round chubby cheeks; short round stubby legs and soft round paws, no visible joints. '
        'Fur colors: soft charcoal-black (not pure black, about #3B3532) on the top of the head, the back of the ears, the back and the top of the tail; '
        'warm tan (about #D9A066) on the sides of the muzzle, the legs and two small round tan eyebrow dots above the eyes; '
        'cream-white (about #FFF3E2) on the muzzle, cheeks, throat, chest, belly, the inside of the legs and the underside of the tail. '
        'Upright small triangular ears with rounded tips and cream insides. A fluffy tail curled up in a ring over the back (signature Shiba curl), '
        'cream underneath. Large round dark eyes placed low on the face with two white highlights each; small black oval nose; '
        'a happy open "Shiba smile" mouth with a tiny pink tongue; soft low-saturation peach blush. '
        'A light teal collar with a small round golden name tag. '
        'Clean rounded dark brown outlines of even medium width (slightly lighter than the black fur so the outline stays visible), '
        'flat colors with at most one very soft shade, no gradients, no texture, not realistic.')

NEG = ('realistic, 3D render, photo, gradient background, ground, cast shadow, text, watermark, signature, multiple different dogs, '
       'inconsistent markings, straight tail, floppy ears, extra limbs, cropped head, cropped tail, blurry, thick heavy shading, '
       'pure black blob without details')


def spec(n):
    return (f'Sprite sheet, {n} frames in a single horizontal row, each frame 512x512 (whole image {512 * n}x512), '
            'same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, '
            'leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, '
            'smooth animation sequence.')


# (group, [(file, chinese name, frames, action, per-frame notes)])
ACTIONS = [
    ("必需动作（先做这 8 个，做完就能在程序里使用）", [
        ("idle_sit.png", "坐着待机", 4,
         "Front view, sitting upright facing the viewer like a good dog, gentle breathing idle loop, curled tail wagging softly behind.",
         "Frame 1: normal sitting pose, mouth closed in a small smile. Frame 2: body slightly puffed (breathing in), tail tip tilted left. "
         "Frame 3: normal pose with eyes closed (blink). Frame 4: mouth open in a happy pant with the tongue out a little, tail tip tilted right."),
        ("walk.png", "走路", 8,
         "Side view trotting to the right, cheerful puppy trot, legs alternating, body bobbing, curled tail bouncing on the back, ears up.",
         "Standard four-legged trot cycle in 8 frames, diagonal legs move together, head and curled tail bounce slightly with each step "
         "with a small delay, frame 8 loops seamlessly back to frame 1."),
        ("jump.png", "跳跃", 5,
         "Side view facing right, an excited puppy jump.",
         "Frame 1: crouching low to gather power, tail wagging. Frame 2: hind legs pushing off, body stretching up. "
         "Frame 3: in the air with legs tucked, ears flapping up. Frame 4: in the air, legs extending to land. Frame 5: landing with body squashed."),
        ("fall.png", "下落", 2,
         "Side view facing right, falling through the air, body slightly stretched, ears flipped up by the wind, tail uncurled a little, surprised face.",
         "Two alternating frames: ears and tail flutter slightly."),
        ("land.png", "落地", 3,
         "Side view facing right, landing on the ground on all four paws.",
         "Frame 1: just touched down, body squashed. Frame 2: bouncing back, slightly stretched. Frame 3: back to normal standing, tail curled again."),
        ("dangle.png", "被拎起", 4,
         "Front view, being held up by the scruff of its neck like a puppy, hanging down by gravity, legs dangling limply, "
         "tail hanging and swaying, ears slightly back, a sheepish embarrassed smile, no hand or person visible.",
         "Gentle swinging loop left and right, legs and tail follow with a slight delay."),
        ("knock.png", "扒门", 4,
         "Side view facing right, standing up a little on the hind legs and scratching at an invisible door in front of it with one front paw, "
         "tail wagging, eager face.",
         "Frame 1: raising the front paw. Frame 2: paw scratching down on the door. Frame 3: paw pulled back up. Frame 4: scratching down again."),
        ("happy.png", "开心", 4,
         "Front view, overjoyed puppy: eyes closed in ^ ^ smiling shape, mouth wide open with the tongue out, a little hop, "
         "tail wagging so fast it shows two or three short motion lines, short yellow sparkle lines near the head.",
         "Frame 1: crouching slightly. Frame 2: hopping off the ground. Frame 3: highest point with sparkle lines. Frame 4: landing back down."),
    ]),
    ("推荐：穿梭、纸条和传文件", [
        ("walk_note.png", "叼纸条走路", 8,
         "Side view trotting to the right with exactly the same trot cycle, proudly holding a small folded white paper note in its mouth.",
         "Same 8-frame trot cycle as a normal walk, diagonal legs move together, the note stays in the mouth and bobs "
         "with the head, frame 8 loops back to frame 1."),
        ("walk_parcel.png", "叼包裹走路", 8,
         "Side view trotting to the right with exactly the same trot cycle, carrying a small brown cardboard parcel "
         "tied with string in its mouth, very proud of the job.",
         "Same 8-frame trot cycle as a normal walk, diagonal legs move together, the parcel stays in the mouth and bobs "
         "with the head, frame 8 loops back to frame 1."),
        ("peek.png", "探头", 4,
         "Side view facing right, crouching low with the body stretched forward and the head poking forward curiously, "
         "as if peeking around a corner; ears up, nose sniffing, big curious eyes.",
         "Frame 1: crouched low, head starting to poke forward. Frame 2: head stretched forward, sniffing. "
         "Frame 3: same, eyes blink. Frame 4: same, one ear twitches."),
        ("stick_note.png", "贴便签", 5,
         "Side view facing right, standing up on its hind legs and pressing a small yellow sticky note onto an "
         "invisible wall in front of it with both front paws.",
         "Frame 1: standing, holding the yellow note in its mouth. Frame 2: rising on hind legs, taking the note in "
         "its front paws. Frame 3: stretching up and pressing the note forward and up. "
         "Frame 4: patting the note flat with one paw. Frame 5: back on four paws, looking up at it proudly, tail wagging."),
    ]),
    ("推荐：坐下、起身和被撸", [
        ("sit_down.png", "坐下", 4,
         "The puppy stops trotting and sits down, turning from a side view (facing right) to a front view facing the viewer.",
         "Frame 1: side view facing right, standing still at the end of a step (same pose as the first frame of walking). "
         "Frame 2: hind legs bending, hips lowering, body starting to turn towards the viewer. "
         "Frame 3: hips almost down, three-quarter view. "
         "Frame 4: sitting, front view facing the viewer, exactly the same pose as the normal sitting idle."),
        ("stand_up.png", "起身", 4,
         "The puppy gets up from sitting and turns to trot away to the right: from a front view to a side view facing right.",
         "Frame 1: sitting, front view facing the viewer (same as the normal sitting idle). "
         "Frame 2: lifting its hips, body starting to turn to the right. "
         "Frame 3: standing up, three-quarter view. "
         "Frame 4: side view facing right, standing and ready to trot (same pose as the first frame of walking)."),
        ("petted.png", "被撸", 6,
         "Front view sitting, being patted on the head by an invisible hand: eyes closed in bliss, ears folded back flat "
         "(happy \"airplane ears\"), head pushing up into the hand, tail wagging, cheeks a little more blushed, one or two tiny pink hearts.",
         "Gentle loop: Frame 1: eyes closed, head tilted left. Frame 2: head pushing up. Frame 3: head tilted right. "
         "Frame 4: head pushing up, a tiny heart appears. Frame 5: head tilted left, heart floats up. "
         "Frame 6: head back to center, heart fades."),
    ]),
    ("推荐：闲时动作", [
        ("sleep.png", "睡觉", 4,
         "Side view facing right, curled up asleep in a round donut shape, nose tucked into the fluffy tail, eyes peacefully closed.",
         "Slow breathing loop: Frame 1: normal. Frame 2: body slightly puffed. Frame 3: body most puffed. Frame 4: body slightly puffed."),
        ("look_around.png", "东张西望", 6,
         "Front view sitting, alertly looking left and right, ears perked up.",
         "Frame 1: looking straight ahead. Frame 2: head turning to the left. Frame 3: looking left. "
         "Frame 4: back to center. Frame 5: head turning to the right. Frame 6: looking right."),
        ("groom.png", "挠痒痒", 6,
         "Front view sitting, scratching behind one ear with a hind leg like a dog, eyes half closed in relief, tongue slightly out.",
         "Frame 1: sitting, lifting one hind leg. Frame 2: hind paw reaching behind the ear. Frame 3: scratching, paw up. "
         "Frame 4: scratching, paw down. Frame 5: scratching, paw up. Frame 6: putting the leg down, a satisfied shake of the head."),
        ("stretch.png", "伸懒腰", 6,
         "Side view facing right, a big dog play-bow stretch: front legs reaching forward on the ground, chest low, rear end raised high, curled tail up.",
         "Frame 1: standing. Frame 2: front paws reaching forward. Frame 3: chest lowered, rear raised. "
         "Frame 4: full stretch, eyes squinting, mouth open. Frame 5: coming back up. Frame 6: standing."),
        ("yawn.png", "打哈欠", 5,
         "Front view sitting, big sleepy yawn with the tongue curling.",
         "Frame 1: sitting, drowsy. Frame 2: mouth opening, eyes squinting. Frame 3: mouth wide open, tongue curled up, head tilted up, "
         "ears back. Frame 4: mouth closing. Frame 5: sleepy blink."),
        ("love.png", "撒娇", 4,
         "Front view sitting, affectionate and happy, eyes closed in a smile, head tilted, tail wagging, a small pink heart floating above the head.",
         "Frame 1: head tilted, smiling with closed eyes. Frame 2: a small heart appears. "
         "Frame 3: the heart floats up and grows. Frame 4: the heart fades out."),
    ]),
    ("推荐：表情", [
        ("curious.png", "歪头", 3,
         "Front view sitting, the classic dog head tilt of curiosity, one ear up and one ear slightly tilted, a brown question mark \"?\" above the head.",
         "Frame 1: normal. Frame 2: head tilts, question mark appears. Frame 3: head tilted more."),
        ("surprised.png", "惊讶", 3,
         "Front view, startled: eyes wide open as white circles with small dark pupils, ears straight up, a red exclamation mark \"!\" above the head.",
         "Frame 1: normal. Frame 2: body suddenly stretches up, eyes wide, exclamation mark appears. "
         "Frame 3: settling down slightly, still surprised."),
        ("wave.png", "握手", 4,
         "Front view sitting, offering a paw like \"shake hands\": one round front paw raised forward beside the face, happy smile.",
         "Loop: Frame 1: paw raised low. Frame 2: paw raised higher. Frame 3: paw tilted, a tiny wave. Frame 4: paw back to the middle."),
    ]),
    ("可选：玩耍和情绪", [
        ("sad.png", "委屈", 3,
         "Front view sitting, sad \"puppy eyes\": ears drooping back and down, big watery eyes looking up, small frown, "
         "tail uncurled and lying flat on the ground.",
         "Frame 1: sitting, ears starting to droop. Frame 2: ears fully down, eyes watery with a small tear sparkle. "
         "Frame 3: a small sigh, shoulders slumped."),
        ("roll.png", "翻肚皮", 6,
         "Side view, rolling over playfully to show its belly.",
         "Frame 1: lying on its side, facing right. Frame 2: rolling onto its back, paws in the air. "
         "Frame 3: on its back, cream belly up, wiggling happily, tongue out. Frame 4: rolling further over. "
         "Frame 5: back on its belly. Frame 6: sitting up with a happy face."),
        ("pounce.png", "扑", 6,
         "Side view facing right, a playful puppy pounce at something on the ground ahead of it.",
         "Frame 1: play-bow, front low, rear up, tail wagging. Frame 2: bouncing in place. "
         "Frame 3: crouching to leap. Frame 4: leaping forward. "
         "Frame 5: in the air, front paws reaching forward. Frame 6: landing with both front paws pressed down on the target."),
    ]),
    ("第三批：和别的宠物一起玩（可选）", [
        ("nuzzle.png", "蹭蹭", 4,
         "Side view facing right, leaning forward with the neck stretched out, gently nuzzling something just in front of "
         "its nose (nothing is drawn there), eyes closed happily, a soft smile; the tip of the nose is the front-most point.",
         "Frame 1: leaning forward, nose reaching out. Frame 2: nose rubbing up a little, head tilted. "
         "Frame 3: nose rubbing down, eyes closed in a happy curve. Frame 4: back to frame 1, ears relaxed. "
         "No hearts or other effects in the picture; only this one character."),
        ("play_bow.png", "邀玩", 4,
         "Side view facing right, a play bow inviting a friend to play: front legs and chest pressed low to the ground, "
         "rear end raised high, tail up and wagging, happy open mouth, eyes bright.",
         "Frame 1: dropping into the play bow. Frame 2: full play bow, tail to the left. "
         "Frame 3: same, a little bounce, tail to the right. Frame 4: same as frame 2. Only this one character."),
        ("run.png", "快跑", 6,
         "Side view running fast to the right, playful chase: a bounding gallop, longer strides than walking, "
         "body stretched out, ears swept back, tail streaming behind, happy face.",
         "Six-frame gallop cycle: gathered, pushing off, stretched in the air, front paws landing, gathered again, "
         "frame 6 loops seamlessly back to frame 1. Feet that touch the ground are on the baseline."),
        ("high_five.png", "击掌", 4,
         "Side view facing right, standing up on its hind legs and raising one front paw forward and up for a high five "
         "with a friend in front of it (nothing is drawn there), big happy smile.",
         "Frame 1: standing on four paws, looking forward. Frame 2: rising onto its hind legs. "
         "Frame 3: one front paw raised forward. Frame 4: paw at its highest, pad facing forward (to the right), "
         "held there. No sparkles or other effects in the picture; only this one character."),
    ]),
]

L = []
w = L.append
w("# 豆包（柴犬）生图提示词（可直接复制）\n")
w("每个代码框就是一条完整的消息，整段复制发给生图工具即可。\n")
w("## 角色设定\n")
w("- **名字**：豆包，一只原创的 Q 版黑柴幼犬，开朗、有点憨。")
w("- **毛色**：炭黑色的头顶、耳背和后背（不是纯黑，在深色任务栏上也看得清）；黄褐色的脸颊两侧、四肢和两颗圆圆的\"豆豆眉\"；奶白色的嘴、脸颊、胸口、肚子和尾巴内侧。")
w("- **标志**：尾巴卷成一个圈翘在背上，竖着的小三角耳，咧嘴的\"柴犬笑\"，浅青绿色项圈挂一个金色圆牌。")
w("- **和小橘的区别**：狗的走路是小跑；\"洗脸\"换成用后腿挠耳朵；\"打招呼\"换成\"握手\"；\"敲门\"换成用爪子扒门。文件名不变，程序照常播放。")
w("- **比例和规格**：和小橘一样（头约占身高 55%，每帧 512×512，脚底离底边约 32 像素），两只宠物在屏幕上大小一致。\n")
w("## 使用方法\n")
w("1. **先发第 0 条**生成角色设定图，多试几次直到满意。")
w("2. 之后每一条都要**附上这张设定图**一起发，保证每个动作都是同一只狗。")
w("3. 一次只发一条、只要一张图。")
w("4. 工具有\"负面提示词\"输入框的话，把下面这段填进去：\n")
w("```\n" + NEG + "\n```\n")
w("5. 生成的图按每条标题里的文件名保存，放到 `lanpet/sprites/doubao/` 文件夹（里面已经有 `pet.json`）。"
  "实际帧数和要求不一样时，在文件名里写上帧数，例如 `walk_6.png`。设定图存成 `reference.png` 放在同一个文件夹（程序不会读它）。")
w("6. **前 8 个必需动作做完就能用**：运行 `build\\lanpet.exe --check-pet sprites\\doubao --render-sheet check.png` 检查，"
  "再运行 `build.ps1`，就能在\"换个宠物…\"里选豆包（它是内置宠物，随发布包分发）。其余动作缺图时会用相近的动作代替。\n")
w("**检查要点**：每帧是不是同一只狗（豆豆眉、白色口鼻、卷尾、项圈一致）；角色大小是否一致；脚底是否在同一高度；侧面动作是否朝右；"
  "黑色部分是否还能看清轮廓。\n")
w("---\n")
w("## 0. 角色设定图（最先做）\n")
w("```\n请生成一张图片：\n\n" + CHAR + "\n\n"
  "Character design sheet / turnaround: front view sitting, side view standing facing right, back view showing the curled tail, "
  "on a plain #00FF00 green background, same character in all views, consistent markings, eyebrow dots and collar, "
  "evenly spaced, full body, no text.\n```\n")

n = 1
for group, items in ACTIONS:
    w("---\n")
    w(f"## {group}\n")
    for fname, cn, frames, action, notes in items:
        w(f"### {n}. {cn} → `{fname}`（{frames} 帧）\n")
        w("```\n请参考附图中的这只柴犬（保持完全相同的长相、比例、毛色分布、豆豆眉、卷尾和项圈），生成一张图片：\n\n"
          + CHAR + "\n\n" + action + " " + notes + "\n\n" + spec(frames) + "\n```\n")
        n += 1

with open(out, "w", encoding="utf-8") as f:
    f.write("\n".join(L))
print(n - 1, "actions written")
