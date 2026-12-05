# lanpet 通信协议和代码结构（v0.13）

给要改代码的人看。用户说明见 [README](../README.md)。

## 代码结构

| 文件 | 负责什么 |
|---|---|
| `src/main.cpp` | 命令行参数、各模块的创建和连接、托盘菜单、各种弹窗流程、测试参数 |
| `src/Discovery.*` | 发现：UDP 信标的收发、在线电脑列表 |
| `src/PeerLink.*` | TCP 消息：一行 JSON 一问一答；加密、认证、防重放；明文只用于加入小组的核对握手 |
| `src/Trust.*`、`src/Crypto.*` | 本机身份密钥（X25519 + 派生的 Ed25519，Windows 上 DPAPI 保存）；可以通信的电脑名单（由小组决定）；Monocypher 的封装 |
| `src/Pairing.*` | 加入小组前的 6 位数字核对（先承诺后公开 + 确认 MAC） |
| `src/Group.*` | 小组：签名记录、重放、投票规则、记录同步、常用名单 |
| `src/Yard.*` | 本机的所有宠物：自己的、来做客的、分身；串门、叫回、邀请、断线处理、分身排队 |
| `src/Play.*` | 同一屏幕上的宠物一起玩：打招呼、送别、闻一闻、追着玩、一起打盹（只在本机编排，不发消息） |
| `src/PetWidget.*` | 一只宠物的窗口：走路、动作、敲门交接、送纸条/包裹、问问题、在窗口上走 |
| `src/Broadcast.*` | 群发：发送、回执、补发、限流、免打扰 |
| `src/Polls.*` | 问大家：发问、收票、结果卡片 |
| `src/FileTransfer.*` | 传文件：包裹单、分块拉取、断点 |
| `src/PetSync.*`、`src/PetPacks.*` | 宠物包的扫描、指纹、从主人那里拉取 |
| `src/Courier.*` | 叫一下、剪贴板、提醒 |
| `src/StickyNote.*` | 桌面便签（纸条、群发） |
| `src/Ledges.*` | 别的程序窗口的顶边（Windows / X11） |
| `src/Ux.*` | 弹窗、通知、菜单的样式和通用对话框 |
| `src/SpriteKitten.*`、`src/Kitten*.*` | 序列帧宠物和代码画的小猫 |
| `src/TestClock.h` | 时钟（测试时可以偏移、假装别的时区） |

## 发现信标（UDP 28455）

每 2 秒发到组播 `239.255.45.45` 和各网卡的广播地址，一个 JSON：

| 字段 | 含义 |
|---|---|
| `app`、`v` | `"lanpet"`、协议版本 `2`（低于 2 的忽略） |
| `id`、`name`、`port` | 安装编号（UUID）、电脑名、TCP 端口 |
| `petAway` | 自己的宠物出门了 |
| `guests` | 正在这里做客的宠物的主人 id |
| `open` | 现在收客人（没谢绝来访、来客不到 3 只） |
| `gid`、`gname`、`gsize`、`gd` | 所在小组的编号、名字、人数、记录摘要（不在小组里时为空） |
| `t`、`tz` | 本机时钟（秒）、UTC 偏移（秒） |
| `bye` | 正常退出时发一次 |

7 秒收不到就视为离线。信标不签名，只用来找到对方；能不能通信看小组。

## TCP 消息（28454）

每个连接发一行 JSON、收一行 JSON。加密的消息外层是 `{v, from: 发送方公钥, e: 临时公钥, box}`，`box` 里是带 `ts`（秒）的消息本身；会话密钥由临时密钥和双方长期密钥协商，回复用同一把密钥加密。时间戳和接收方自己的时钟相差超过 300 秒的拒收（回明文的 `clock skew`，带 `peerTime`），同一个临时公钥只收一次。发送方收到 `clock skew` 时记下"对方比我快多少"（按对方公钥记），马上用对方的时间重发一次，以后发给它的都带对方的时间，所以两台电脑的时钟不用一样。`peerTime` 没有认证：伪造的只会让下一条被拒，而那条的拒绝又会带回正确的时间。

只收"可以通信的电脑"的加密消息：自己是成员时 = 其他成员 + 投票中的申请人；自己在申请时 = 组员；刚核对完、等申请送来时 = 核对的那台组员。

### 加入小组的核对（明文，见 `Pairing.h`）

| 消息 | 方向 | 内容 |
|---|---|---|
| `pair-start` | 申请方 → 组员 | `fromId`、`from`、`pk`、`spk`、`commit = BLAKE2b(nA)` |
| `pair-ok` | 回复 | `pk`、`spk`、`nonce`、`group`（组名，对方还没小组时为空） |
| `pair-reveal` | 申请方 → 组员 | `nonce`（对方核对承诺） |
| `pair-shown` | 回复 | 两边各自显示 6 位数字 |
| `pair-confirm` | 申请方 → 组员 | `mac`：用户点了"一致"；回 `pair-done`（组员也确认了）或 `pair-wait` |
| `pair-cancel` | 任一方 | `mac`：用户点了"不一致" |

6 位数字 = BLAKE2b(`lanpet-sas2` ‖ 申请方两把公钥 ‖ 组员两把公钥 ‖ nA ‖ nM)。`mac` = BLAKE2b(`lanpet-join-mac` ‖ X25519 共享密钥 ‖ `confirm`/`cancel` ‖ 上面那串)。双方都确认后：组员写"提议加入"记录并把全部记录推给申请方；申请方等投票结果。

### 小组（`Group.h`）

| 消息 | 内容 |
|---|---|
| `group-sync` | 请求 `{gid, have: [记录编号]}`，回复 `{records: 对方缺的记录, want: 自己缺的编号}` |
| `group-push` | `{gid, records}`：新记录，或补给对方的记录 |

记录在传输和保存时是 `{b: 记录正文（紧凑 JSON 字符串）, s: Ed25519 签名}`，签名对象就是 `b` 的字节，记录编号是 `b` 的 BLAKE2b 前 16 字节。正文里都有 `t`（类型）、`gid`、`by`（作者 id）、`at`（毫秒，总晚于作者见过的所有记录）、`n`（随机数）：

| `t` | 其他字段 | 规则 |
|---|---|---|
| `found` | `name`、`m`（建组人的 id/name/pk/spk） | 第一条有效的 `found` 建组，建组人是第一个成员 |
| `propose` | `kind: join\|kick`、`subject`（id/name/pk/spk） | 只有成员能提；提议人算赞成；同一台电脑同时只有一个提议；被移出 24 小时内的加入提议无效 |
| `vote` | `pid`（提议的记录编号）、`yes` | 每个成员一票，先投的算；被提议移出的电脑不能投 |
| `leave` | — | 作者离开 |
| `rename` | `name` | 改组名 |
| `list` | `lid`、`name`、`ids` 或 `del` | 常用名单（后写的覆盖） |

每台电脑把同一 `gid` 的记录按 (`at`, 编号) 排序后重放：作者必须是当时的成员、签名用作者的公钥验证通过。每条记录之后重新计算所有未决提议：加入需要赞成数 × 2 > 成员数；移出需要赞成数 × 2 > 除被移出者外的成员数；反对数 × 2 ≥ 投票人数就不通过；加入 24 小时、移出 72 小时后过期。成员变了会接着重新计算其他提议。

### 宠物（`Yard.h`）

| 消息 | 内容 |
|---|---|
| `offer` | 宠物走到屏幕边缘时敲门：`ownerId`、`ownerName`、`purpose`（`visit` 串门 / `errand` 跑腿 / `home` 回主人家）、`enterFrom`、`petName`、`petColor`、`pack {id, hash, name}`、`note`、`noteFrom`、`parcel`、`parcelFromName`；回 `accept` 或 `reject` |
| `recall` | 主人 → 做客的电脑：让宠物回家 |
| `invite` | 请对方的宠物过来做客 |
| `set-pack` | 主人换了宠物包，正在做客的宠物跟着换：`id`、`hash`、`name` |
| `ping` | 回 `pong` |

### 宠物包同步（`PetSync.h`）

| 消息 | 内容 |
|---|---|
| `pack-info` | 请求 `id`、`hash`；回复 `name` 和 `files`（每个文件的 `name`、`size`、`sha256`） |
| `pack-chunk` | 请求 `id`、`hash`、`file`（文件名）、`offset`、`len`（最多 512 KB）；回复 `data`（base64） |

接收方只收 `*.png` 和 `pet.json`，检查每个文件和整体指纹后才使用。

### 传文件（`FileTransfer.h`）

宠物只带"包裹单"（`offer.parcel`：传输编号、文件名、大小）。对方点"接收"后：

| 消息 | 内容 |
|---|---|
| `file-chunk` | 接收方向发送方拉一块：`transfer`、`file`（文件序号）、`offset`、`length`（最多 1 MB，同时 4 块），回 `file-data` |
| `file-done` / `file-decline` | `transfer`：收完了 / 不收了 |

发送方只把数据给包裹单上写的收件电脑；包裹单 2 小时后失效。

### 叫一下、剪贴板、提醒（`Courier.h`）

| 消息 | 内容 |
|---|---|
| `nudge` | `from`、`text`（最多 60 字） |
| `clip` | `from`、`clip {kind: text\|link\|image, ...}` |
| `reminder` | `from`、`text`（最多 100 字）、`when`（UTC，ISO 格式） |

### 群发（`Broadcast.h`）

| 消息 | 内容 |
|---|---|
| `bcast` | `bid`、`text`（最多 200 字）、`fromName`、`created`（毫秒）、`petName`、`petColor`、`pack`；回 `ok` = 送到 |
| `bcast-read` | `bid`：对方撕掉了便签（读了） |

发送方每 3 秒（以及有电脑上线时）检查一次：还没送到的、对方在线的就重发；同一个 `bid` 重复收到直接回 `ok`。接收方拒收同一台电脑 55 秒内的第二条（回带"1 分钟"的理由，发送方不再重发）；其他拒收（比如对方还不知道自己在组里）会再试。已读回执发不出去时也会重试。

### 问大家（`Polls.h`）

| 消息 | 内容 |
|---|---|
| `poll-ask` | `poll {id, question, options, fromId, fromName, ask, names}` 和宠物外观；对方排队来一个分身问 |
| `poll-vote` | `id`、`choice`（选项序号，`-1` 不参与）、`name`：每个回答直接发给发起的电脑 |

发起的电脑在所有人都回答后、或等待时间 + 25 秒后出结果；之后的回答更新结果卡片。

## 版本兼容

- 0.11 起每台电脑一只宠物，信标升级到第 2 版。
- 0.12 起用小组代替两两配对，核对握手带签名公钥（`spk`）。
- 0.13 起问大家用分身（`poll-ask`），加了群发。

组里的电脑要用同一个版本；改了消息格式的版本，CHANGELOG 开头会写"不兼容"。
