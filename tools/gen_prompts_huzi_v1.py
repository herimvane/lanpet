"""Writes docs/huzi-prompts.md: image-generation prompts for "虎子", a chibi white tiger cub,
one prompt per action strip of the pet pack (see docs/pet-pack.md).

    python tools/gen_prompts_huzi.py docs/huzi-prompts.md
"""
import sys

out = sys.argv[1]

CHAR = ('"Huzi", an original chibi white tiger cub, acts tough and brave but is soft-hearted underneath. '
        'Big head and small sturdy body, head about 55% of total height, round full cheeks with fluffy cheek tufts; '
        'short thick legs and oversized round paws (a cub that will grow big), no visible joints. '
        'Fur colors: snow white (about #FAFAF7) all over, with a very light cool grey shade only where needed; '
        'bold charcoal-black (about #2B2B2E) tiger stripes: three short stripes on the forehead arranged like the Chinese character "王", '
        'stripes on the cheeks, a few curved stripes over the back, shoulders and legs; '
        'a thick tail with four black rings and a black tip. '
        'Round ears, black on the back with a white spot in the middle, pale pink insides. '
        'Big round ice-blue eyes with dark pupils and two white highlights each, slightly determined eyebrows; '
        'pink nose; small "ω" mouth that shows two tiny fangs when it opens; very soft light peach blush. '
        'Accessory: a dark navy blue bandana around the neck, tied at the side. '
        'Clean rounded dark charcoal outlines of even medium width (clearly visible on a white background too), '
        'flat colors with at most one very soft shade, no gradients, no texture, not realistic, no green anywhere.')

NEG = ('realistic, 3D render, photo, gradient background, ground, cast shadow, text, watermark, signature, multiple different animals, '
       'orange tiger, yellow fur, leopard spots, snow leopard, cat with orange fur, green clothes, '
       'inconsistent stripes, missing forehead stripes, missing bandana, extra limbs, cropped head, cropped tail, blurry, '
       'thick heavy shading, scary, angry, aggressive, blood')


def spec(n):
    return (f'Sprite sheet, {n} frames in a single horizontal row, each frame 512x512 (whole image {512 * n}x512), '
            'same character size in every frame, feet on the same baseline about 32 px above the bottom edge, centered, '
            'leave room above the head, plain #00FF00 green background (or transparent), no ground, no shadow, no text, '
            'smooth animation sequence.')


# (group, [(file, chinese name, frames, action, per-frame notes)])
ACTIONS = [
    ("必需动作（先做这 8 个，做完就能在程序里使用）", [
        ("idle_sit.png", "坐着待机", 4,
         "Front view, sitting upright facing the viewer with the chest puffed out proudly, big front paws planted, tail swaying behind, "
         "gentle idle loop.",
         "Frame 1: normal proud sitting pose. Frame 2: body slightly puffed (breathing in), tail tip tilted left. "
         "Frame 3: normal pose with eyes closed (blink). Frame 4: ears twitching, tail tip tilted right."),
        ("walk.png", "走路", 8,
         "Side view walking to the right with a confident little swagger, heavy big paws, shoulders rolling, head up, tail held out behind "
         "with a slight curve.",
         "Standard four-legged walk cycle in 8 frames, diagonal legs alternate, shoulders and head bob slightly with each heavy step, "
         "tail sways with a small delay, frame 8 loops seamlessly back to frame 1."),
        ("jump.png", "跳跃", 5,
         "Side view facing right, a powerful little jump.",
         "Frame 1: crouching low, rear end up, gathering power. Frame 2: hind legs pushing off, body stretching up. "
         "Frame 3: in the air with legs tucked. Frame 4: in the air, big front paws reaching to land. Frame 5: landing with body squashed."),
        ("fall.png", "下落", 2,
         "Side view facing right, falling through the air, legs spread with paws wide open, ears and tail blown upward, surprised face.",
         "Two alternating frames: ears and tail flutter slightly."),
        ("land.png", "落地", 3,
         "Side view facing right, landing on the ground on all four big paws.",
         "Frame 1: just touched down, body squashed. Frame 2: bouncing back, slightly stretched. Frame 3: back to a proud standing pose."),
        ("dangle.png", "被拎起", 4,
         "Front view, being held up by the scruff of its neck like a cub carried by its mother, hanging down by gravity, "
         "big paws dangling limply, tail hanging and swaying, a grumpy pouting face (pretending not to like it), no hand or person visible.",
         "Gentle swinging loop left and right, legs and tail follow with a slight delay."),
        ("knock.png", "拍门", 4,
         "Side view facing right, rising slightly on the hind legs and batting at an invisible door in front of it with one big front paw.",
         "Frame 1: raising the big paw. Frame 2: paw hitting forward. Frame 3: paw pulled back. Frame 4: hitting forward again."),
        ("happy.png", "开心（小吼一声）", 4,
         "Front view, very proud and happy: a little hop while letting out a tiny cute roar, mouth open showing two small fangs, "
         "eyes closed in a confident grin, short sound lines and yellow sparkle lines near the head (no text).",
         "Frame 1: crouching slightly. Frame 2: hopping off the ground, mouth opening. Frame 3: highest point, mini roar with sound lines. "
         "Frame 4: landing back down, proud grin."),
    ]),
    ("推荐：穿梭、纸条和传文件", [
        ("walk_note.png", "叼纸条走路", 8,
         "Side view walking to the right with exactly the same walk cycle, holding a small folded white paper note in its mouth.",
         "Same 8-frame walk cycle as a normal walk, the note stays in the mouth and bobs with the head, frame 8 loops back to frame 1."),
        ("walk_parcel.png", "叼包裹走路", 8,
         "Side view walking to the right with exactly the same walk cycle, carrying a small brown cardboard parcel tied with string "
         "in its mouth, like a hunter bringing home its prey.",
         "Same 8-frame walk cycle as a normal walk, the parcel stays in the mouth and bobs with the head, frame 8 loops back to frame 1."),
        ("peek.png", "潜伏探头", 4,
         "Side view facing right, stalking low like a hunter, belly close to the ground, head poking forward around a corner, "
         "ears forward, focused blue eyes.",
         "Frame 1: crouched low, head starting to poke forward. Frame 2: head stretched forward, watching. Frame 3: same, eyes blink. "
         "Frame 4: same, tail tip twitches."),
        ("stick_note.png", "贴便签", 5,
         "Side view facing right, standing up on its hind legs and slapping a small yellow sticky note onto an "
         "invisible wall in front of it with one big front paw.",
         "Frame 1: standing, holding the yellow note in its mouth. Frame 2: rising on hind legs, taking the note in its front paws. "
         "Frame 3: stretching up and pressing the note forward and up. Frame 4: slapping the note flat with one big paw. "
         "Frame 5: back on four paws, looking up at it proudly."),
    ]),
    ("推荐：坐下、起身和被撸", [
        ("sit_down.png", "坐下", 4,
         "The tiger cub stops walking and sits down, turning from a side view (facing right) to a front view facing the viewer.",
         "Frame 1: side view facing right, standing still at the end of a step (same pose as the first frame of walking). "
         "Frame 2: hind legs bending, hips lowering, body starting to turn towards the viewer. Frame 3: hips almost down, three-quarter view. "
         "Frame 4: sitting, front view facing the viewer, exactly the same pose as the normal sitting idle."),
        ("stand_up.png", "起身", 4,
         "The tiger cub gets up from sitting and turns to walk away to the right: from a front view to a side view facing right.",
         "Frame 1: sitting, front view facing the viewer (same as the normal sitting idle). Frame 2: lifting its hips, body starting to turn right. "
         "Frame 3: standing up, three-quarter view. "
         "Frame 4: side view facing right, standing and ready to walk (same pose as the first frame of walking)."),
        ("petted.png", "被撸", 6,
         "Front view sitting, being stroked on the head by an invisible hand: trying to look cool but melting anyway, eyes closed in bliss, "
         "head pushing up into the hand, ears relaxed, a slight blush, one or two tiny pink hearts.",
         "Gentle loop: Frame 1: eyes closed, head tilted left. Frame 2: head pushing up. Frame 3: head tilted right. "
         "Frame 4: head pushing up, a tiny heart appears. Frame 5: head tilted left, heart floats up. Frame 6: head back to center, heart fades."),
    ]),
    ("推荐：闲时动作", [
        ("sleep.png", "睡觉", 4,
         "Side view facing right, sprawled asleep on its belly with the chin resting on its big crossed front paws, tail wrapped around, "
         "eyes peacefully closed.",
         "Slow breathing loop: Frame 1: normal. Frame 2: body slightly puffed. Frame 3: body most puffed. Frame 4: body slightly puffed."),
        ("look_around.png", "巡视", 6,
         "Front view sitting, alertly scanning left and right like guarding its territory.",
         "Frame 1: looking straight ahead. Frame 2: head turning to the left. Frame 3: looking left, eyes narrowed. "
         "Frame 4: back to center. Frame 5: head turning to the right. Frame 6: looking right, eyes narrowed."),
        ("groom.png", "舔爪子", 6,
         "Front view sitting, licking one big front paw and wiping its face with it, eyes closed.",
         "Frame 1: lifting one big front paw. Frame 2: licking the paw. Frame 3: paw wiping over the cheek. "
         "Frame 4: licking again. Frame 5: paw wiping over the ear. Frame 6: putting the paw down."),
        ("stretch.png", "伸懒腰", 6,
         "Side view facing right, big cat stretch: front legs reaching far forward with claws spread a little, chest low, rear end raised.",
         "Frame 1: standing. Frame 2: front paws reaching forward. Frame 3: chest lowered, rear raised. "
         "Frame 4: full stretch, eyes squinting, mouth open showing small fangs. Frame 5: coming back up. Frame 6: standing."),
        ("yawn.png", "打哈欠", 5,
         "Front view sitting, huge sleepy yawn showing its small fangs and pink tongue.",
         "Frame 1: sitting, drowsy. Frame 2: mouth opening, eyes squinting. Frame 3: mouth wide open, head tilted up, ears back. "
         "Frame 4: mouth closing. Frame 5: sleepy blink."),
        ("love.png", "撒娇", 4,
         "Front view sitting, a little embarrassed affection: looking away with a blush, tail curling into a heart-like shape behind it, "
         "a small pink heart floating above the head.",
         "Frame 1: looking away, blushing. Frame 2: a small heart appears. Frame 3: the heart floats up and grows. Frame 4: the heart fades out."),
    ]),
    ("推荐：表情", [
        ("curious.png", "好奇", 3,
         "Front view sitting, head tilted with curiosity, ears forward, a dark question mark \"?\" above the head.",
         "Frame 1: normal. Frame 2: head tilts, question mark appears. Frame 3: head tilted more."),
        ("surprised.png", "炸毛", 3,
         "Front view, startled: back arched, fur bristling all over so it looks bigger, tail puffed up, eyes wide open as white circles "
         "with small dark pupils, a red exclamation mark \"!\" above the head.",
         "Frame 1: normal. Frame 2: suddenly arched and puffed up, eyes wide, exclamation mark appears. Frame 3: still puffed, settling slightly."),
        ("wave.png", "举爪打招呼", 4,
         "Front view sitting, raising one big front paw beside its face in a cool \"yo\" greeting, a confident half smile.",
         "Loop: Frame 1: paw raised, tilted left. Frame 2: paw in the middle. Frame 3: paw tilted right. Frame 4: paw in the middle."),
    ]),
    ("可选：玩耍和情绪", [
        ("sad.png", "委屈", 3,
         "Front view sitting, sulking: ears flattened to the sides, eyes looking down and a little watery, pouting, tail lying flat.",
         "Frame 1: sitting, ears starting to droop. Frame 2: ears fully down, eyes watery with a small tear sparkle. "
         "Frame 3: a small sigh, shoulders slumped."),
        ("roll.png", "打滚", 6,
         "Side view, rolling over playfully like a big cat.",
         "Frame 1: lying on its side, facing right. Frame 2: rolling onto its back, big paws in the air. "
         "Frame 3: on its back, white belly up, batting at the air happily. Frame 4: rolling further over. "
         "Frame 5: back on its belly. Frame 6: sitting up with a proud face."),
        ("pounce.png", "猛扑", 6,
         "Side view facing right, a hunting pounce at something on the ground ahead of it.",
         "Frame 1: crouched low, eyes locked forward. Frame 2: rear end wiggling to the left. Frame 3: rear end wiggling to the right. "
         "Frame 4: leaping forward powerfully. Frame 5: in the air, big front paws reaching forward. "
         "Frame 6: landing with both big front paws pinning the target."),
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
w("# 虎子（小白虎）生图提示词（可直接复制）\n")
w("每个代码框就是一条完整的消息，整段复制发给生图工具即可。\n")
w("## 角色设定\n")
w("- **名字**：虎子，一只原创的 Q 版小白虎幼崽。爱装酷、逞强，其实心很软。")
w("- **毛色**：雪白的毛，炭黑色的老虎条纹：额头三道短纹排成\"王\"字，脸颊、背、肩、腿上有弯纹；粗尾巴上四个黑环、黑尾尖。")
w("- **标志**：额头\"王\"字纹，冰蓝色大眼睛，背面黑色带白斑的圆耳朵，比身体大一号的肉爪子，深海军蓝的领巾。")
w("- **性格动作**：")
w("  - 坐着挺胸；走路有点小大摇大摆，爪子沉。")
w("  - \"开心\"是蹦起来小吼一声，露出两颗小虎牙。")
w("  - \"惊讶\"是弓背炸毛；\"探头\"像潜伏的猎手；\"扑\"是猛扑把东西按住。")
w("  - 被拎起来时板着脸假装不乐意；被撸时想装酷却还是融化了；\"撒娇\"是别过脸、脸红。")
w("  - 走路帧率调低到 10，显得稳重。")
w("  - 文件名和其他宠物一致，程序不用改。")
w("- **白色角色要注意**：轮廓用深炭灰色、粗细均匀，这样在白色窗口前也看得清。身上不能有绿色（绿色背景抠图会把它抠掉），提示词里已经禁止。")
w("- **比例和规格**：和小橘一样（头约占身高 55%，每帧 512×512，脚底离底边约 32 像素）。\n")
w("## 使用方法\n")
w("1. **先发第 0 条**生成角色设定图，多试几次直到满意。")
w("2. 之后每一条都要**附上这张设定图**一起发，保证每个动作都是同一只小白虎。")
w("3. 一次只发一条、只要一张图。")
w("4. 工具有\"负面提示词\"输入框的话，把下面这段填进去：\n")
w("```\n" + NEG + "\n```\n")
w("5. 生成的图按每条标题里的文件名保存，放到 `lanpet/sprites/huzi/` 文件夹（虎子已内置；给新角色用时换成自己的文件夹）（里面已经有 `pet.json`）。"
  "实际帧数和要求不一样时，在文件名里写上帧数，例如 `walk_6.png`。设定图存成 `reference.png` 放在同一个文件夹（程序不会读它）。")
w("6. **前 8 个必需动作做完就能用**：运行 `build\\lanpet.exe --check-pet sprites\\huzi --render-sheet check.png` 检查。"
  "全部做完后告诉我，检查没问题就把虎子放进内置宠物。\n")
w("**检查要点**：每帧是不是同一只小白虎（额头\"王\"字、条纹位置、尾巴四个环、蓝领巾一致）；角色大小是否一致；脚底是否在同一高度；"
  "侧面动作是否朝右；别画成黄色老虎或雪豹；表情是可爱的逞强，不要真的凶。\n")
w("---\n")
w("## 0. 角色设定图（最先做）\n")
w("```\n请生成一张图片：\n\n" + CHAR + "\n\n"
  "Character design sheet / turnaround: front view sitting, side view standing facing right, back view showing the stripes and tail rings, "
  "on a plain #00FF00 green background, same character in all views, consistent stripes, forehead marking and navy bandana, "
  "evenly spaced, full body, no text.\n```\n")

n = 1
for group, items in ACTIONS:
    w("---\n")
    w(f"## {group}\n")
    for fname, cn, frames, action, notes in items:
        w(f"### {n}. {cn} → `{fname}`（{frames} 帧）\n")
        w("```\n请参考附图中的这只小白虎（保持完全相同的长相、比例、条纹位置、额头王字纹、尾巴环纹和深蓝领巾），生成一张图片：\n\n"
          + CHAR + "\n\n" + action + " " + notes + "\n\n" + spec(frames) + "\n```\n")
        n += 1

with open(out, "w", encoding="utf-8") as f:
    f.write("\n".join(L))
print(n - 1, "actions written")
