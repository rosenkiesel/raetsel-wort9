/* raetsel-wort9 web version - same state machine as the C console app.
   All input types (keys, mouse, taps) are always accepted; which of them a
   device actually produces depends only on its input layer. */
"use strict";

const FREE = 1;
const NWORDS = 8;

let S = null;
let lang = "de";

function upper(s) {
    return s.replace(/ß/g, "ẞ").toUpperCase();
}

function wordChars(dataIdx) {
    return Array.from(WORDLISTS[lang][dataIdx]);
}

function blockOfMeta(cell) {
    const mr = Math.floor(cell / 9), mc = cell % 9;
    return Math.floor(mr / 3) * 3 + Math.floor(mc / 3);
}

function gridContains(g, r, c) {
    return r >= g.baseRow && r < g.baseRow + 3 && c >= g.baseCol && c < g.baseCol + 3;
}

function gridCellsAdjacent(g, r1, c1, r2, c2) {
    if (!gridContains(g, r1, c1) || !gridContains(g, r2, c2)) return false;
    return Math.abs(r1 - r2) + Math.abs(c1 - c2) === 1;
}

function gridCharRaw(g, r, c) {
    if (!gridContains(g, r, c)) return "";
    const local = (r - g.baseRow) * 3 + (c - g.baseCol);
    const k = PATHS_INV[g.chosenPath][local];
    if (k < 0) return "";
    return wordChars(g.wordIdx)[k];
}

function gridCharAt(g, r, c) {
    const ch = gridCharRaw(g, r, c);
    return ch === "" ? "" : upper(ch);
}

function gridCharMatches(g, r, c, dataIdx, n) {
    const at = gridCharRaw(g, r, c);
    if (at === "") return false;
    return upper(at) === upper(wordChars(dataIdx)[n]);
}

function shuffle(a) {
    for (let i = a.length - 1; i > 0; i--) {
        const j = Math.floor(Math.random() * (i + 1));
        [a[i], a[j]] = [a[j], a[i]];
    }
    return a;
}

function newGame() {
    const list = WORDLISTS[lang];
    const picked = shuffle([...Array(list.length).keys()]).slice(0, NWORDS);
    picked.sort((a, b) => (upper(list[a]) < upper(list[b]) ? -1 : 1));

    const cells = shuffle([0, 2, 3, 4, 5, 6, 7, 8]);
    const blocks = [];
    for (let i = 0; i < 9; i++) blocks.push({ chosenPath: -1, wordIdx: -1, baseRow: -1, baseCol: -1 });
    const blockOfWord = [];
    for (let w = 0; w < NWORDS; w++) {
        const cell = cells[w];
        blocks[cell] = {
            chosenPath: Math.floor(Math.random() * PATH_COUNT),
            wordIdx: picked[w],
            baseRow: Math.floor(cell / 3) * 3,
            baseCol: (cell % 3) * 3,
        };
        blockOfWord[w] = cell;
    }
    S = { blocks, words: picked, blockOfWord, state: new Array(NWORDS).fill(0),
          cursor: 0, active: -1, trace: [], done: false };
    render();
}

function slotOfBlock(blk) {
    const data = S.blocks[blk].wordIdx;
    return S.words.indexOf(data);
}

function inTrace(cell) {
    return S.trace.includes(cell);
}

function tryMatchFirst() {
    if (S.active < 0 || S.trace.length > 0) return;
    const blk = blockOfMeta(S.cursor);
    const mr = Math.floor(S.cursor / 9), mc = S.cursor % 9;
    if (gridCharMatches(S.blocks[blk], mr, mc, S.words[S.active], 0))
        S.trace = [S.cursor];
}

function moveCursor(dmr, dmc) {
    const mr = Math.floor(S.cursor / 9) + dmr, mc = S.cursor % 9 + dmc;
    if (mr < 0 || mr >= 9 || mc < 0 || mc >= 9) return;
    S.cursor = mr * 9 + mc;
    tryMatchFirst();
}

function deactivate() {
    if (S.active >= 0) S.state[S.active] = 0;
    S.active = -1;
    S.trace = [];
}

function startTrace(w, autoMatch) {
    if (S.state[w] === 2) return;
    deactivate();
    S.active = w;
    S.state[w] = 1;
    S.trace = [];
    if (autoMatch) tryMatchFirst();
}

function extendTrace(dmr, dmc) {
    const last = S.trace[S.trace.length - 1];
    const mr = Math.floor(last / 9) + dmr, mc = last % 9 + dmc;
    if (mr < 0 || mr >= 9 || mc < 0 || mc >= 9) return deactivate();
    const cell = mr * 9 + mc;
    const g = S.blocks[blockOfMeta(last)];
    if (!gridCellsAdjacent(g, Math.floor(last / 9), last % 9, mr, mc)) return deactivate();
    if (!gridCharMatches(g, mr, mc, S.words[S.active], S.trace.length)) return deactivate();
    if (inTrace(cell)) return deactivate();
    S.trace.push(cell);
    S.cursor = cell;
    if (S.trace.length === 9) {
        S.state[S.active] = 2;
        S.active = -1;
        S.trace = [];
        if (S.state.every(st => st === 2)) S.done = true;
    }
}

function isNeighborOfCursor(meta) {
    const dmr = Math.floor(meta / 9) - Math.floor(S.cursor / 9);
    const dmc = meta % 9 - S.cursor % 9;
    return Math.abs(dmr) + Math.abs(dmc) === 1;
}

function clickCell(meta) {
    if (S.active >= 0) {
        if (S.trace.length === 0) { S.cursor = meta; tryMatchFirst(); render(); return; }
        const dmr = Math.floor(meta / 9) - Math.floor(S.cursor / 9);
        const dmc = meta % 9 - S.cursor % 9;
        if (Math.abs(dmr) + Math.abs(dmc) !== 1) return;
        extendTrace(dmr, dmc);
    } else {
        S.cursor = meta;
    }
    render();
}

function clickWord(w) {
    if (S.active === w && S.state[w] === 1) { deactivate(); render(); return; } // toggle off
    startTrace(w, false); // ARMED
    render();
}

function handleKey(key) {
    const dirs = { ArrowUp: [-1, 0], ArrowDown: [1, 0], ArrowLeft: [0, -1], ArrowRight: [0, 1] };
    if (dirs[key]) {
        const [dmr, dmc] = dirs[key];
        if (S.active >= 0) {
            if (S.trace.length > 0) extendTrace(dmr, dmc);
            else { deactivate(); render(); return; } // ARMED + Pfeiltaste -> NAVIGATING
        } else moveCursor(dmr, dmc);
    } else if (key >= "1" && key <= "8") {
        startTrace(Number(key) - 1, true); // DIGIT -> direkt solving, wenn Cursor-Buchstabe passt
    } else if (key === "q" || key === "Q") {
        toggleLangChooser();
        return;
    } else {
        return;
    }
    render();
}

function render() {
    const board = document.getElementById("board");
    board.innerHTML = "";
    for (let br = 0; br < 3; br++) {
        for (let bc = 0; bc < 3; bc++) {
            const blk = br * 3 + bc;
            const div = document.createElement("div");
            div.className = "block" + (blk === FREE ? " free" : "");
            const g = S.blocks[blk];
            for (let r = 0; r < 3; r++) {
                for (let c = 0; c < 3; c++) {
                    const cell = document.createElement("div");
                    const metaCell = ((blk === FREE ? br * 3 : g.baseRow) + r) * 9 + ((blk === FREE ? bc * 3 : g.baseCol) + c);
                    cell.className = "cell" + (blk === FREE ? " freecell" : "");
                    cell.textContent = blk === FREE ? "" : gridCharAt(g, g.baseRow + r, g.baseCol + c);
                    cell.dataset.meta = metaCell;
                    if (blk !== FREE) {
                        const slot = slotOfBlock(blk);
                        if (slot >= 0 && S.state[slot] === 2) cell.classList.add("solved");
                        else if (S.active >= 0 && inTrace(metaCell)) cell.classList.add("active");
                        else cell.classList.add("idle");
                    }
                    if (metaCell === S.cursor) cell.classList.add("cursor");
                    if (S.active < 0 || S.trace.length === 0 || isNeighborOfCursor(metaCell)) {
                        cell.classList.add("nav");
                        cell.onclick = () => clickCell(metaCell);
                    }
                    div.appendChild(cell);
                }
            }
            board.appendChild(div);
        }
    }

    const list = document.getElementById("wordlist");
    list.innerHTML = "";
    for (let w = 0; w < NWORDS; w++) {
        const li = document.createElement("li");
        li.textContent = (w + 1) + " " + upper(Array.from(WORDLISTS[lang][S.words[w]]).join(""));
        li.className = S.state[w] === 2 ? "solved" : S.state[w] === 1 ? "active" : "idle";
        li.onclick = () => clickWord(w);
        list.appendChild(li);
    }
    document.getElementById("status").textContent =
        S.done ? "Alle Wörter gelöst! (q = Sprache/neues Spiel)"
               : "Pfeiltasten: Cursor / Wort ablaufen | 1-8: Wort wählen | q: Sprache wählen";

    const mode = S.done ? "WON" : S.active < 0 ? "NAVIGATING" : S.trace.length > 0 ? "SOLVING" : "ARMED";
    const traceStr = S.trace.map(c => {
        const g = S.blocks[blockOfMeta(c)];
        return c + "(" + gridCharAt(g, Math.floor(c / 9), c % 9) + ")";
    }).join(" ");
    document.getElementById("debug").value =
        "mode: " + mode + "\n" +
        "cursor: " + S.cursor + " (row " + Math.floor(S.cursor / 9) + ", col " + (S.cursor % 9) + ")\n" +
        "active: " + (S.active >= 0 ? (S.active + 1) + " " + upper(Array.from(WORDLISTS[lang][S.words[S.active]]).join("")) : "-") + "\n" +
        "trace: " + (traceStr || "-");
}

function toggleLangChooser() {
    const lc = document.getElementById("langchooser");
    lc.style.display = lc.style.display === "none" ? "block" : "none";
}

function setLang(l) {
    lang = l;
    document.getElementById("langchooser").style.display = "none";
    newGame();
}

document.addEventListener("keydown", e => {
    if (["ArrowUp", "ArrowDown", "ArrowLeft", "ArrowRight", " "].includes(e.key)) e.preventDefault();
    handleKey(e.key);
});

document.getElementById("board").addEventListener("mouseover", e => {
    if (!e.target.dataset || S.active >= 0) return;
    const m = Number(e.target.dataset.meta);
    if (!isNaN(m) && m !== S.cursor) {
        S.cursor = m;
        render();
    }
});

newGame();
