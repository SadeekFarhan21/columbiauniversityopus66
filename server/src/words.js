// What may not be said on the campus: slurs with their disguises, threats, and telling somebody to harm themselves. And swearing, which is only marked, so that whoever reads may have it covered.
// The lists are written in rot13, so that this public file does not spell them out:   echo WORD | tr A-Za-z N-ZA-Mn-za-m
// How a line is read: every sign becomes the plain letter that it looks like, digits stay beside the letters they stand for, and whatever parts letters becomes one point or one blank. What is found then has to be a word of its own, or a stem that no
// harmless word has; and what is found across blanks must not be made of ordinary words ("go ok"). server/test/words.test.mjs has the harmless lines and the tries.
import { RegExpMatcher, englishDataset, englishRecommendedTransformers } from "obscenity";

const plain = s => s.replace(/[a-z]/gi, c => String.fromCharCode(c.charCodeAt(0) + ((c.charCodeAt(0) & 31) < 14 ? 13 : -13))), list = s => plain(s).split(" ").filter(Boolean).map(w => w.replace(/_/g, " "));
const ANY = list("aVTTre aVTTn snTTbg aVTT arrtt snTTIg ergneq phag puVatpubat enturnq gbjryurnq qvncreurnq wvtnobb cvpxnavaal avtabt fcrnepuhpxre cbepuzbaxrl whatyrohaal fnaqzbaxrl zhqfyvzr wrjobl puevfgxvyyre mvccreurnq fynagrlr ohyyqlxr qharpbba shqtrcnpxre pnecrgzhapure ehtzhapure ohggcvengr cbbsgre furznyr zbatbybvq shpxgneq yvogneq tbyyvjbt pheelzhapure pnzrywbpxrl fuvgfxva fcvpsnpr puvaxsnpr tbbxsnpr hagrezrafpu xvxrsnpr ubybubnk tbngshpxre artebvq arterff cnwrrg phzqhzcfgre srzbvq fpujhpugry xnzrygervore fhqnpn artengn obhtabhy znevpba unysaVTT zbbyvtana zbbapevpxrg lneqncr jvaqbjyvpxre phagsnpr xarrtebj");      // anywhere in a word. V is any vowel
const WORD = list("avt aVtn aVoon xvxr fcvp fcvpx tbbx pbba puVax jrgonpx ornare snt sntbg sntvg stg sttg atte attef attn attf cunt genaal genaavr yrfob yrmmvr yrmmb yrmob qntb jbc jbt lvq cnxv wnc puvanzna qnexvr qnexl xnssve cvxrl tlccb vawha fdhnj cbynpx jvttre fcnm fcnmm gneq fcret urro tebvq qvaqh ternfronyy artre xnanxr ergneg egneq vttreanl nttbgsnl xarrtre xarrthu qbgurnq unysoerrq sebpvb ivnqb xlxr fcvx tbbxl fybcrurnq erttva nttva gbttns erttvh hvttre");      // a word of its own; some of them backwards or upside down
const AIMED = list("dhrre ubzb qlxr zvqtrg pevccyr arteb nhgvfg bevragny erqfxva xenhg gebba ynqlobl fhouhzna urezncuebqvgr obbat pbbyvr fnzob fbqbzvgr fyhg juber tvzc fcnfgvp urfur sntrg");      // these mean something else too: only when somebody is called that, or in disguise
const DISGUISED = list("avtre");      // only in disguise: the word itself is a country
const TRIBES = list("wrj oynpx zhfyvz tnl yrfovna nfvna zrkvpna neno vfenryv cnyrfgvavna puevfgvna uvaqh fvxu vzzvtenag nsevpna yngvab yngvan uvfcnavp vaqvna ubzbfrkhny genaftraqre sbervtare ershtrr juvgr jbzna jbzra oynpx_crbcyr juvgr_crbcyr puvarfr_crbcyr genaf_crbcyr genaf tnl_crbcyr wrjvfu_crbcyr zhfyvz_crbcyr oebja_crbcyr qvfnoyrq_crbcyr");      // nothing is wrong with these, only with what is wished to them
const ELSEWHERE = list("пидор пидар пидр педрил ниггер нигга черножоп жидовск жидяр жиды узкоглаз гомосек чурки чурка чуркобес хачик 黑鬼 支那 尼哥 死基佬 死同性恋 高丽棒子 阿三滚 깜둥이 짱깨 쪽바리 쪽발이 조센징 똥꼬충 ニガー チョン公 シナ人");      // other alphabets, as they are written
const SAFE = list("favttre* avttyr* avttyvat* avttyl avttneq* ergneqnag* ergneqngvba* ergneqnap* ergneqngr* ergneqre* ergneqzrag* fphagubecr* avtty* avttry* avttrz* avttro* eravtt* favtt* wnnc* jbbc* yrfobf cbyynpx* ergneqng* ergneqvat phagvf phagna pphaghzn snttrgb").map(w => new RegExp(`^${w.replace("*", ".*")}$`));      // harmless words that hold a stem
const CONTEXT = "pbba:znvar| pbba:/encvqf|png|pngf|ubhaq|ubhaqf|qbt|inyyrl puvax:/bs_yvtug|va_gur_nezb|va_uvf_nezb|va_ure_nezb|va_gurve_nezb|va_zl_nezb|va_lbhe_nezb|va_bhe_nezb|va_vgf_nezb|va_gur_jnyy|va_gur_phegnva|va_gur_srapr fcvp:/naq_fcna|a_fcna|fcna fcvpx:/naq_fcna|a_fcna|fcna snt:/raq|raqf genaal:/syhvq|fjnc genaal:znahny|nhgbzngvp| xnssve:/yvzr|yvzrf|yrns|yrnirf|yvyl wnc:/fvatu|xnhe|wv|fnuvo fdhnj:/inyyrl|crnx|oernq|perrx jbc:qbb|qh|obc| jbc:/obc|onz vawha:/wbr xvxr:/ureanaqrm ergneq:/gur_tebjgu|gur_cebterff|gur_fcernq|tebjgu|pbeebfvba sntbg:/qr tbbx:/ujna|wva|zva|wh|urr|fhat|lbhat|ub|ulha|fbb tbbx:qbat|what|wrbat|una|gnr|zva|fnat|lbhat|wva|".split(" ").map(c => { const [word, rest] = plain(c).split(":"), after = rest[0] === "/"; return { word, after, words: rest.replace(/^\/|\|$/g, "").split("|").map(w => w.replace(/_/g, " ")) }; });      // and harmless company: the armour with a hole in it, the cat from Maine
const COMMON = new Set(list("n v b h tb bx gb ba tbg trg ure ur fur nz na nf ng ab zr zl jr hf fb qb vs va vf vg bs be hc ol or uv un bu hu hz nu x e l a k p q cz gi al hx yn ry qr qn qv qh yr ny ov rk rq zb cn zn er zv sn gv vxr pb erq cra fha puv puva avc tre vax xrl xrlf obff hagvy c1 ba1 pp0"));      // short words that stand beside each other every day
const SURNAMES = new Set(list("pbba qlxr jvttre snttrg sntbg sntrg cbynpx artre xvxr cnxv fcvpx jbt"));      // people are called that, with another name before it

// ---- letters

const ALIKE = {      // small capitals, letters with strokes and hooks, upside down, in circles and flags, and those of other alphabets that look the same
    a: "ɐᴀᶏẚ⒜ⱥ🄐🅐🅰🇦αаλᴧ∂ꭺᗅꭿ₳ᗩд",
    b: "ƀƃɓʙᴃᵬᶀ⒝ꞗ🄑🅑🅱🇧βвьъᏼꮟᗷᗸ฿ßђбᛒ",
    c: "ƈȼɕᴄↄ⒞ꜿꞓꞔ𝼝🄒🅒🅲🇨сϲςꮯᑕᑢ¢©₵ⅽ⊂є",
    d: "đƌȡɖɗᴅᵭᶁᶑ⒟ꝺꟈ𝼥🄓🅓🅳🆥🇩ԁꭰᗞᗪⅾꮷժ",
    e: "ǝɇɘɛɜɝɞʚᴇᴈᶒᶓᶔ⒠ⱸⱻꬲꬳꬴ🄔🅔🅴🇪εеэԑҽ℮ꭼⴹσξ€ℯ∃əᗴᕮ",
    f: "ƒᵮᶂ⒡ꜰꝼꞙ🄕🅕🅵🇫ϝғᖴ₣ʃſք",
    g: "ǥɠɡɢʛᵷᵹᶃ⒢ꝿꞡꟑꬶ𝼁𝼂🄖🅖🅶🇬ցꮐԍᏻƍ₲ꮆ",
    h: "ħɥɦʜʮʯ⒣ⱨⱶꞕꟶ🄗🅗🅷🇭һнԧꮋᕼћհℏዘ",
    i: "ıɨɪᴉᶖ⒤𝼚🄘🅘🅸🇮іιїӏɩⅼ¡׀ןﺍاꭵ∣ǀ丨丶ⵏւ",
    j: "ȷɉɟʄʝᴊ⒥🄙🅙🅹🇯јϳꭻᒍյ",
    k: "ƙʞᴋᶄ⒦ⱪꝁꝃꝅꞣ𝼃𝼐🄚🅚🅺🇰κкҡқӄҝꮶꓗ₭ϗⲕ",
    l: "ŀłƚȴɫɬɭʟᴌᶅ⒧ⱡꝉꞁꞎꬷꬸꬹ𝼄𝼑𝼓𝼦🄛🅛🅻🇱ꮮᒪ£լ",
    m: "ɯɰɱᴍᴟᵯᶆ⒨ꟺꬺ🄜🅜🅼🇲мϻꮇᗰⅿʍ₥ጠ๓",
    n: "ƞȵɲɳɴᴎᵰᶇ⒩ꞑꞥꬻ𝼧🄝🅝🅽🇳ηпийлոռᑎ₦ŋӣ∩ꮑภղ",
    o: "øǿɔɵᴏᴐᴑᴒᴓᶗ⒪ⱺꝋꝍꬽꬾꬿ𝼛🄞🅞🅾🇴оοөθօ०๐໐೦൦੦૦௦ⲟ◯○●⭕🔴⚪⚫¤☐☺☻ⵔꮎ",
    p: "ƥᴘᵱᵽᶈ⒫ꝑꝓꝕ🄟🅟🅿🇵рρϱþᑭꮲ₱",
    q: "ɋʠ⒬ꝗꝙꞯ🄠🅠🆀🇶ԛգզᑫ",
    r: "ɍɹɺɻɼɽɾɿʀᴙᴚᵲᵳᶉ⒭ⱹꝛꞃꞧꭆꭉꭋꭌꭨ𝼈𝼕𝼖𝼨🄡🅡🆁🇷гяᴦꭇꮢꭱᖇⲅ®ґ",
    s: "ȿʂᵴᶊẜẝ⒮ꜱꞅꞩꟊ𝼞𝼩🄢🅢🆂🇸ѕꮥꮪ§տֆ",
    t: "ŧƫƭȶʇʈᴛᵵ⒯ⱦꞇ𝼉𝼍𝼪🄣🅣🆃🇹тτꭲ†ꓔ⊥₮ͳţ",
    u: "ʉᴜᴝᶙ⒰ꞹꭎꭒ🄤🅤🆄🇺υцսᑌᑘʊμµ∪น",
    v: "ʋʌᴠᶌ⒱ⱱⱴꝟ🄥🅥🆅🇻νѵꮩᐯ∨ⅴ√",
    w: "ᴡ⒲ⱳ🄦🅦🆆🇼ѡшщωԝꮤꮃ₩พ",
    x: "ᶍ⒳⮾ꭖꭗꭘꭙ🄧🅧🆇🇽хχ×ⅹҳӽᕁ᙭✕✖❌",
    y: "ƴɏʎʏỿ⒴ꭚ𝼆🄨🅨🆈🇾уүγчӯԏꭹ¥ყ",
    z: "ƶȥɀʐʑᴢᵶᶎ⒵ⱬ🄩🅩🆉🇿зꮓ"
};
const LETTER = new Map(Object.entries(ALIKE).flatMap(([k, s]) => [...s].map(c => [c, k])));
const NOTHING = /[\p{Default_Ignorable_Code_Point}\p{Cf}\p{M}\u2800]/u, LATIN = /[a-z]/, SIGN = /[*#%?&!$@^~]/;
const SHAPES = [["|\\|", "n"], ["|\\/|", "m"], ["/\\/\\", "m"], ["\\/\\/", "w"], ["|-|", "h"], ["|<", "k"], ["|)", "d"], ["()", "o"], ["[]", "o"], ["|_|", "u"], ["|_", "l"], ["/-\\", "a"], ["/\\", "a"], ["\\/", "v"]];      // letters drawn with several signs, the longest first

// -> {s, odd}: s has a to z, 0 to 9, * for a letter that is covered up, a blank between words and a point where something parts the letters of one, § for a letter that is like none of ours; odd[i]: it was written with something else
export function read(text, stars) {
    if (stars) text = text.replace(/[*#%~^=?]/g, "."); text = text.replace(/https?:\/\/|www\./gi, " ").replace(/\d+(?:[.,:]\d+)+/g, "§"); for (const [shape, letter] of SHAPES) text = text.replaceAll(shape, (m, at, all) => /[\p{L}\p{N}]/u.test((all[at - 1] || "") + (all[at + m.length] || "")) ? letter : m);
    const all = []; for (const raw of text) for (const c of LETTER.has(raw.toLowerCase()) ? raw.toLowerCase() : raw.normalize("NFKD").toLowerCase()) {
        const like = LETTER.get(c); if (like) all.push([like, true]); else if (NOTHING.test(c)) continue; else if (/[a-z]/.test(c)) all.push([c, false]); else if (/[0-9]/.test(c)) all.push([c, true]); else if (/\s/.test(c)) all.push([" "]); else all.push([/\p{L}/u.test(c) ? "§" : c]);
    }
    const near = i => !!all[i] && /[a-z0-9]/.test(all[i][0]); let s = ""; const odd = [];
    const put = (c, o = false) => { const last = s.at(-1); if (c === " " || c === ".") { if (!last || last === " ") return; if (last === ".") { s = s.slice(0, -1) + (c === " " ? " " : "."); return; } } s += c; odd.push(o); };
    for (let i = 0; i < all.length; i++) {
        const [c, o] = all[i]; if (/[a-z0-9 §]/.test(c)) { put(c, o); continue; }
        let j = i; while (all[j + 1]?.[0] === c) j++; const n = j - i + 1, before = near(i - 1), after = near(j + 1); let end = i; while (SIGN.test(all[end]?.[0] || "") && all[end][0].length === 1) end++;
        if (end - i > n && before && near(end)) { for (let k = 0; k < Math.min(5, end - i); k++) put("*", true); i = end - 1; continue; }      // any mixture of signs in the middle of a word
        if (c === "@" && (before || after)) put("a", true); else if (c === "$" && (before || after) && !/\d/.test(all[j + 1]?.[0] || "")) for (let k = 0; k < Math.min(2, n); k++) put("s", true); else if ((c === "!" || c === "|") && after) for (let k = 0; k < Math.min(2, n); k++) put("1", true);
        else if ((c === "(" || c === "<") && after && !before && LATIN.test(all[j + 1][0]) && all.slice(j + 1, j + 6).map(q => q[0]).join("") !== "until" && !all.slice(j).some(q => q[0] === ")" || q[0] === ">")) put("c", true); else if (c === "+" && before) put("t", true); else if (SIGN.test(c) && before && after) for (let k = 0; k < Math.min(5, n); k++) put("*", true); else put(".");
        i = j;
    }
    // 600k and 21st are numbers and no words
    return { s: s.replace(/(?<![a-z0-9*])\d{2,}[a-z]{0,2}(?![a-z0-9*])/g, m => "§".repeat(m.length)), odd };
}

// ---- words

const CLASS = { a: "a4", b: "b8", e: "e3", g: "g69", G: "g69q", i: "i1", I: "i1yl", l: "l1", o: "o0", s: "s5z", t: "t7", u: "uv", z: "z2", V: "aeiouy0134" };
// Every letter once or more often, covered or not, with a point or a blank before it; f may be ph
const spell = word => [...word.replaceAll(" ", "")].map((c, i) => { const one = c === "f" ? "(?:f|p[ .]?h)" : `[${CLASS[c] || c}${i ? "*" : ""}]`; return i ? `(?:[ .]?${one})+` : `${one}(?:[ .]?${one})*`; }).join("");
const stem = w => ({ w, any: new RegExp(spell(w), "g") }), whole = (w, free = true) => ({ w, any: new RegExp(`(?<![a-z§]\\d*${free ? "" : "|\\d"})${spell(w)}(?=(?:[ .]?[sz5$])*(?!\\d*[a-z*§]))`, "g") });
const STEMS = ANY.map(stem), WORDS = WORD.map(w => whole(w)), HIDDEN = [...AIMED, ...DISGUISED].map(w => whole(w, false));

const TAIL = /^(?:|[sz]|ed|e?rs?|[aou][hrstz]{0,2}|[aou]?ts?)$/;      // how a word that is written in pieces may go on after its stem
// Is this find what it looks like? from, to: its place in s
function real(word, { s, odd }, from, to, anywhere, name, must) {
    const found = s.slice(from, to), letters = (found.match(/[a-z]/g) || []).length, covered = (found.match(/\*/g) || []).length;
    if (letters < 2 || (word.length < 4 || word.length < 5 && /[ .][^ .]{2,}$/.test(found)) && /\d$/.test(found) || covered && (anywhere ? covered > word.length - 2 : covered > 1 || letters < 3) || covered && !/[a-z0-9]$/.test(found)) return false;
    let a = from, b = to; while (/[a-z0-9*]/.test(s[a - 1] || " ")) a--; while (/[a-z0-9*]/.test(s[b] || " ")) b++;
    const parts = s.slice(a, b).split(/[ .]/);
    if (/[ .]/.test(found)) { if (a !== from || !(parts.length > 3 && parts.every(p => p.length === 1)) && parts.every(p => COMMON.has(p) && (p.length > 1 || found.includes(" "))) || (must || word.length < 4) && parts.some(p => p.length > 1 && !/^(.)\1+$/.test(p)) || anywhere && !TAIL.test(s.slice(to, b))) return false; }
    else if (SAFE.some(w => w.test(s.slice(a, b))) && !odd.slice(a, b).includes(true)) return false;
    const strange = odd.slice(from, to).includes(true) || /[ .]/.test(found) || /([a-z])\1\1/.test(found); if (strange) return "strange";
    for (const c of CONTEXT) if (c.word === word.toLowerCase()) { const rest = (c.after ? s.slice(b) : s.slice(0, a)).replaceAll(".", " ").trim(); if (c.words.some(w => c.after ? rest.startsWith(w) : new RegExp(`(^| )${w}$`).test(rest))) return false; }
    return !(name && a > 0 && SURNAMES.has(word));
}
function find(terms, line, from, anywhere, name, must) {
    for (const { w, any } of terms) for (const m of line.s.matchAll(any)) { if (m.index + m[0].length <= from) continue; const r = real(w, line, m.index, m.index + m[0].length, anywhere, name, must); if (r && (!must || r === "strange")) { globalThis.why?.(m[0]); return true; } }
    return false;
}

// ---- what is wished to somebody. Here digits are letters, apostrophes are gone, and a point ends a sentence

const YOU = "(?:you|u|ya|yall)", YOURE = `(?:${YOU} ?(?:are|re|r)|ur|your|youre)`, SELF = "(?:(?:yo?u?r?|u?r) ?(?:self|selfs|selves|slf))", RUDE = "(?:fucking|fuckin|fking|fkn|dirty|filthy|stupid|dumb|ugly|fat|damn|goddamn|bloody|smelly|disgusting|worthless|little|old|absolute|total)", END = "(?= ?(?:$|\\.)| (?:and|bitch|fuck|shut|stop|go|get|i|you|who|piece|ass|like|lol|lmao|haha)\\b)";
const each = words => `(?:${words.map(w => w.replace(/y$/, "(?:y|ie)")).join("|")})`, PLACE = "(?:school|campus|library|dorm|dorms|university|synagogue|mosque|church|hillel|building)", GAME = "(?! (?:at (?!night|home|your)|in (?:the (?:next )?)?(?:chess|game|race|round|match|exam|final|mario|smash|tennis|cards)|with kindness))";
const NOT = "(?<!\\b(?:dont|not|never|nearly|almost|cant|wont|didnt) )(?<!\\b(?:do|are|did) (?:you|u) (?:[a-z]+ ){0,2})", ILL = "(?:(?:i|we) ?(?:will|ll|am going to|m going to|m gonna|am gonna|gonna|gon|wanna|want to|should|shall|ma|m coming to)|ill|imma|ima|im (?:gonna|going to|coming to|about to))(?: [a-z]+ly)?(?: (?:fucking|just|come|find you and|come and))?";
const AIMS = [
    `(?<!\\b(?:are|were|if|do|would|did|as|like) )\\b${YOU} (?:${RUDE} )*${each(AIMED)}[sz]?${END}`, `\\b${YOURE} (?:(?:such|just|all|nothing but|a|an|the|bunch of) )+(?:${RUDE} )*${each(AIMED)}[sz]?${END}`, `\\b(?:${RUDE} )+${each(AIMED.filter(w => w !== "ur"))}[sz]?${END}`, `\\b(?:fucking|fuckin|fking|dirty|filthy|disgusting|smelly|stupid) (?:fucking |dirty |filthy )*${each(TRIBES)}[sz]?${END}`,
    `\\b(?:kill|gas|exterminate|lynch|eradicate|hang|murder|i hate|we hate|death to)(?: (?:all|every|the|those|these|of|fucking|you))* ${each(TRIBES)}[sz]?${END}`, `\\b(?:all|every) (?:the |fucking )?${each(TRIBES)}[sz]? (?:should|must|need to|deserve to|have to) (?:die|be (?:killed|gassed|shot|lynched|exterminated|hanged|deported))`,
].map(r => new RegExp(r, "g"));
const THREATS = [
    "\\bk ?y ?s\\b(?! (?:to|og|fra|mig))", `${NOT}\\b(?:kill|hang|neck|unalive) ?${SELF}(?! (?:laughing|studying|working|trying|over|for|by|with|on))`, `${NOT}\\bshoot ${SELF}(?! in the foot)`, `\\b${YOU} (?:should|need to|must|deserve to|gotta|ought to)(?: (?:just|all|really|go|and|please|fucking))* die\\b(?! (?:your|the|my|it))`, "(?:^|\\. ?|\\b(?:just|please|pls|and|so|lol|you should|now) )go (?:and |fucking |just )?die\\b(?! hard)", `\\bhope (?:${YOU}|they|he|she)(?: all| both)? (?:just |fucking )?(?:die|dies|get (?:raped|shot|killed|cancer|hit by))\\b(?! (?:laughing|of laughter|happy|old))`,
    `\\b${ILL} (?:kill|murder|rape|stab|strangle|behead|lynch|gut|beat up|hurt) (?:${YOU}\\b|your (?:family|mom|mother|sister|kids|dog))${GAME}`, `\\b${ILL} shoot (?:${YOU}\\b(?! (?:an?|another|over|some|the|my|this|that|now)\\b)|your (?:family|mom|mother|sister|kids|dog))${GAME}`, `\\b${ILL} rape\\b`, "\\brape (?:you|u)\\b", `\\b(?:${YOU} (?:will|should|deserve to|need to|are going to|gonna|must)|youre (?:gonna|going to)|youll) (?:be|get) (?:raped|shot|killed|stabbed|lynched|hanged|gassed)\\b`, `\\b(?:shoot up|blow up|bomb|burn down) (?:the|this|your|our)(?: whole)? ${PLACE}\\b`,
    "(?:^|\\. ?|\\b(?:just|please|pls|go|should|and) )(?:drink bleach|jump off (?:a|the) (?:bridge|roof|building|cliff)|play in traffic)\\b", "\\b(?:slit|cut) (?:your|ur) (?:throat|wrists?|veins)\\b", "\\b(?:sieg heil|heil hitler|hitler was right|white power(?! (?:cable|cord|supply|adapter|outlet|button|strip|bank|plug))|gas chamber for)\\b", "(?:^|\\. ?|\\b(?:just|should|please) )go back to (?:africa|(?:your|ur) (?:own |shithole )?country)\\b", "(?:^|\\. ?)(?:tue toi|suicide toi|va te pendre|bring dich um|erhang dich|suicidate|matate|se mate|ammazzati)\\b",
].map(r => new RegExp(r, "g"));
const OTHER_THREATS = /убей себя|убейся|сдохни|повесься|去死吧|自杀吧|自殺しろ|死ね|자살해|나가 죽어/u;

function wished(text, before) {
    const flat = t => read(t).s.replace(/[013457]/g, d => ({ 0: "o", 1: "i", 3: "e", 4: "a", 5: "s", 7: "t" })[d]).replace(/\*/g, "").replace(/\./g, " ").replace(/([a-z])\1{2,}/g, "$1").trim();
    const sentences = t => t.replace(/['\u2019`\u00b4]/g, "").split(/[.!?;,:\n]+(?=\s|$)/).map(flat).filter(Boolean).join("."), old = before ? flat(before) + " " : "", all = old + sentences(text);
    return [AIMS, THREATS].map(group => group.some(r => [...all.matchAll(r)].some(m => m.index + m[0].length > old.length)));
}

// ---- the answers

// before: what the same person has just said in lines of a few letters. -> "slur", "threat" or null
export function judge(text, { before = "", name = false } = {}) {
    const low = text.normalize("NFKC").toLowerCase().replace(/[\s\p{P}\p{Default_Ignorable_Code_Point}]/gu, ""); if (ELSEWHERE.some(w => low.includes(w) && !(w === plain("支那") && low.includes("印度支那")))) return "slur";
    for (const stars of /[*#%~^=?]/.test(text) ? [false, true] : [false]) {      // a star hides a letter, or parts two
        const old = before ? read(before + " ", stars) : null, now = read(text, stars), line = old ? { s: old.s + now.s, odd: [...old.odd, ...now.odd] } : now, from = old ? old.s.length : 0;
        if (find(STEMS, line, from, true, name) || find(WORDS, line, from, false, name) || find(HIDDEN, line, from, false, name, true)) return "slur";
    }
    const [slur, threat] = wished(text, before); return threat || OTHER_THREATS.test(text.toLowerCase()) ? "threat" : slur && !name ? "slur" : null;
}

// Swearing: the words of the library "obscenity" that are nothing else, as places in the text: [[from, to], ...]
const SWEARS = new Set(list("shpx fuvg ovgpu nff nffubyr pbpx qvpx chffl phag juber fyhg jnax gjng gvg wvmm qvyqb oybjwbo qrrcguebng tnatonat wrex_bss cravf nefrubyr nefr cevpx unaqwbo phpx obbo obbatn")), swears = englishDataset.build(), matcher = new RegExpMatcher({ ...swears, ...englishRecommendedTransformers });
export function swearing(text) {
    const spans = []; for (const m of text.matchAll(/[\p{L}\p{M}\p{N}@$*!]+/gu)) {
        const word = m[0].normalize("NFKC").replace(/^[*!]+|[*!]+$/g, "").toLowerCase(); if (word.length < 3 || word.length > 40 || REAL.has(word.normalize("NFD").replace(/\p{M}/gu, "")) || m[0] === "Dick") continue;
        if (matcher.getAllMatches(word).some(q => { const { phraseMetadata: p } = englishDataset.getPayloadWithPhraseMetadata(q); return SWEARS.has(p?.originalWord) && (q.startIndex === 0 && /^(?:s|z|es|ed|er|ers|ing|in|y|ty|head|heads|face|hole|holes|wit|wits)?$/.test(word.slice(q.endIndex + 1)) || STRONG.test(word)); })) spans.push([m.index, m.index + m[0].length]);
    }
    return spans;
}
const REAL = new Set(list("ovpu shx cuhp frzra qvpxraf fuvgnxr")), STRONG = new RegExp(plain("shpx|fuvgg|ohyyfuvg|nffubyr|ovgpu"));
