/* Embedded_Class Quiz Engine v2 — ไม่มี dependency ภายนอก
 * ฟีเจอร์: ตรวจทันทีพร้อมคำอธิบาย · สรุปคะแนน · เกณฑ์ผ่าน (data-pass, default 80%)
 * สุ่มลำดับข้อ (data-random="true") · ลองทำใหม่ · เก็บคะแนนดีสุดใน localStorage
 * ตารางความคืบหน้ารวม: ใส่ <div class="ec-progress-list"></div> ในหน้าที่ต้องการ
 */
(function () {
  "use strict";
  var PREFIX = "ec_progress_";

  function esc(s) {
    return String(s).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
  }

  function shuffle(arr) {
    var i, j, t;
    for (i = arr.length - 1; i > 0; i--) {
      j = Math.floor(Math.random() * (i + 1));
      t = arr[i]; arr[i] = arr[j]; arr[j] = t;
    }
    return arr;
  }

  function load(id) {
    try { return JSON.parse(localStorage.getItem(PREFIX + id)); } catch (e) { return null; }
  }

  function save(id, pct, passed, label) {
    try {
      var prev = load(id);
      if (!prev || pct > prev.pct) {
        localStorage.setItem(PREFIX + id,
          JSON.stringify({ pct: pct, passed: passed, label: label, ts: Date.now() }));
      }
    } catch (e) { /* localStorage อาจถูกปิด — ข้ามไปอย่างเงียบ */ }
  }

  function init(box, index) {
    var data;
    try { data = JSON.parse(box.dataset.quiz); } catch (e) { return; }
    if (!data || !data.length) return;

    var passPct = parseInt(box.dataset.pass || "80", 10);
    var id = box.dataset.id || location.pathname + "#quiz" + index;
    var label = box.dataset.title || document.title || "quiz";
    box.classList.add("quiz-box");

    function bestBadge() {
      var el = document.createElement("p");
      el.className = "quiz-best";
      var b = load(id);
      if (b) {
        el.textContent = "คะแนนดีที่สุดของคุณ (เครื่องนี้): " + b.pct + "% " +
          (b.passed ? "— ผ่านแล้ว" : "— ยังไม่ถึงเกณฑ์ " + passPct + "%");
      } else {
        el.textContent = "เกณฑ์ผ่าน: " + passPct + "% — ตอบให้ครบทุกข้อเพื่อดูสรุปผล";
      }
      return el;
    }

    function render() {
      var qs = data.slice();
      if (box.dataset.random === "true") shuffle(qs);
      var state = { answered: 0, correct: 0 };

      box.innerHTML = "";
      var title = document.createElement("p");
      title.className = "quiz-title";
      title.textContent = "แบบทดสอบความเข้าใจ (" + qs.length + " ข้อ)";
      box.appendChild(title);
      box.appendChild(bestBadge());
      var badgeEl = box.querySelector(".quiz-best");

      var wrap = document.createElement("div");
      box.appendChild(wrap);

      function summary() {
        var pct = Math.round((state.correct / qs.length) * 100);
        var passed = pct >= passPct;
        save(id, pct, passed, label);

        var s = document.createElement("div");
        s.className = "quiz-summary " + (passed ? "pass" : "fail");
        s.textContent = "ผล: " + state.correct + "/" + qs.length + " = " + pct + "% — " +
          (passed
            ? "ผ่านเกณฑ์! ไปทำแบบฝึกหัดและส่งงานกับครูต่อได้"
            : "ยังไม่ผ่าน (ต้องได้ " + passPct + "%) — ทบทวนแล้วกดลองใหม่");

        var retry = document.createElement("button");
        retry.type = "button";
        retry.className = "quiz-option quiz-retry";
        retry.textContent = "ลองทำใหม่";
        retry.addEventListener("click", render);

        s.appendChild(document.createElement("br"));
        s.appendChild(retry);
        wrap.appendChild(s);
        box.replaceChild(bestBadge(), badgeEl);
        badgeEl = box.querySelector(".quiz-best");
      }

      qs.forEach(function (q, qi) {
        var qdiv = document.createElement("div");
        qdiv.className = "quiz-question";

        var qtext = document.createElement("p");
        qtext.className = "quiz-q";
        qtext.textContent = (qi + 1) + ". " + q.q;
        qdiv.appendChild(qtext);

        var opts = document.createElement("div");
        opts.className = "quiz-options";

        q.options.forEach(function (opt, oi) {
          var btn = document.createElement("button");
          btn.className = "quiz-option";
          btn.type = "button";
          btn.textContent = String.fromCharCode(65 + oi) + ". " + opt;
          btn.addEventListener("click", function () {
            if (qdiv.dataset.done) return;
            qdiv.dataset.done = "1";

            var ok = (oi === q.answer);
            if (ok) state.correct++;
            state.answered++;

            var buttons = Array.prototype.slice.call(
              opts.querySelectorAll(".quiz-option"));
            buttons.forEach(function (b) { b.disabled = true; });
            buttons[q.answer].classList.add("correct");
            if (!ok) btn.classList.add("wrong");

            var ex = document.createElement("div");
            ex.className = "quiz-explain";
            ex.textContent = (ok ? "ถูกต้อง! " :
              "ยังไม่ใช่ — เฉลยคือ " + String.fromCharCode(65 + q.answer) + ". ") +
              (q.explain || "");
            qdiv.appendChild(ex);

            if (state.answered === qs.length) summary();
          });
          opts.appendChild(btn);
        });

        qdiv.appendChild(opts);
        wrap.appendChild(qdiv);
      });
    }

    render();
  }

  document.querySelectorAll(".quiz").forEach(function (b, i) { init(b, i); });

  /* ตารางความคืบหน้ารวม (อ่านจาก localStorage ของเครื่องนี้) */
  var list = document.querySelector(".ec-progress-list");
  if (list) {
    var rows = [];
    for (var i = 0; i < localStorage.length; i++) {
      var k = localStorage.key(i);
      if (k && k.indexOf(PREFIX) === 0) {
        var v = load(k.substring(PREFIX.length));
        if (v && v.label) rows.push(v);
      }
    }
    rows.sort(function (a, b) { return (b.ts || 0) - (a.ts || 0); });
    if (!rows.length) {
      list.innerHTML = "<p><em>ยังไม่มีผลการทดสอบในเครื่องนี้ — " +
        "ทำ quiz ท้ายบทเรียนแล้วผลจะปรากฏที่นี่</em></p>";
    } else {
      var html = "<table><thead><tr><th>บทเรียน</th><th>คะแนนดีสุด</th><th>สถานะ</th></tr></thead><tbody>";
      rows.forEach(function (r) {
        html += "<tr><td>" + esc(r.label) + "</td><td>" + r.pct + "%</td><td>" +
          (r.passed ? "ผ่าน" : "ยังไม่ผ่าน") + "</td></tr>";
      });
      list.innerHTML = html + "</tbody></table>";
    }
  }
})();
