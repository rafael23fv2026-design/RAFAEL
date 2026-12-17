const DATA_URL = 'dataset_synthetic.csv';
let baseRows = [];
let rows = [];
let sortState = { key: 'id', asc: true };

const $ = (id) => document.getElementById(id);
const fmt2 = (n) => Number(n).toFixed(2);
const trim = (s) => String(s ?? '').trim();
function escapeHtml(s){ return String(s).replace(/[&<>"']/g, m=>({ '&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;' }[m])); }

function parseCSV(text) {
  const out = []; let row = []; let cur = ''; let inQ = false;
  for (let i = 0; i < text.length; i++) {
    const ch = text[i];
    if (ch === '"') {
      if (inQ && text[i+1] === '"') { cur += '"'; i++; } else inQ = !inQ;
    } else if (ch === ',' && !inQ) { row.push(cur); cur=''; }
    else if ((ch === '\n' || ch === '\r') && !inQ) {
      if (ch === '\r' && text[i+1] === '\n') i++;
      row.push(cur); cur='';
      if (row.length > 1 || (row.length===1 && row[0] !== '')) out.push(row);
      row = [];
    } else { cur += ch; }
  }
  if (cur.length > 0 || row.length > 0) { row.push(cur); out.push(row); }
  if (out.length === 0) return [];
  const header = out[0].map(h => trim(h));
  return out.slice(1).filter(r => r.some(x => trim(x) !== '')).map((r, idx) => {
    const obj = {};
    header.forEach((h, i) => obj[h] = r[i] !== undefined ? r[i] : '');
    obj.__line = idx + 2;
    return obj;
  });
}

function isValidLokasi(s){ return ['jalan','industri','permukiman','taman'].includes(s); }
function isValidRisiko(s){ return ['sangat rendah','rendah','sedang','tinggi','sangat tinggi'].includes(s); }
function toNum(v){ if (trim(v)==='') return {ok:false,val:NaN}; const n=Number(v); return {ok:Number.isFinite(n), val:n}; }
function toInt(v){ const n=toNum(v); if(!n.ok || !Number.isInteger(n.val)) return {ok:false,val:NaN}; return n; }

function validateRecord(r) {
  const reasons = [];
  const required = ['id','nama_lokasi','konsentrasi_a','konsentrasi_b','lokasi_kategori','durasi_paparan_jam','indeks_paparan_gabungan','kategori_risiko','kelompok_rentan','data_origin','seed'];
  for (const k of required) if (trim(r[k]) === '') reasons.push('field wajib kosong: '+k);
  const id = toInt(r.id), a=toNum(r.konsentrasi_a), b=toNum(r.konsentrasi_b), d=toNum(r.durasi_paparan_jam), ip=toNum(r.indeks_paparan_gabungan), kr=toInt(r.kelompok_rentan), seed=toInt(r.seed);
  if (!id.ok) reasons.push('id tidak valid');
  if (!a.ok) reasons.push('konsentrasi_a tidak valid');
  if (!b.ok) reasons.push('konsentrasi_b tidak valid');
  if (!d.ok) reasons.push('durasi_paparan_jam tidak valid');
  if (!ip.ok) reasons.push('indeks_paparan_gabungan tidak valid');
  if (!kr.ok) reasons.push('kelompok_rentan tidak valid');
  if (!seed.ok) reasons.push('seed tidak valid');
  const lokasi = trim(r.lokasi_kategori).toLowerCase();
  const risiko = trim(r.kategori_risiko).toLowerCase();
  if (trim(r.lokasi_kategori) !== '' && !isValidLokasi(lokasi)) reasons.push('kategori lokasi tidak dikenal');
  if (trim(r.kategori_risiko) !== '' && !isValidRisiko(risiko)) reasons.push('kategori risiko tidak dikenal');
  const rangeBad = (id.ok && id.val<=0) || (a.ok && (a.val<0||a.val>500)) || (b.ok && (b.val<0||b.val>300)) || (d.ok && (d.val<0||d.val>24)) || (ip.ok && (ip.val<0||ip.val>100)) || (kr.ok && (kr.val<0||kr.val>1000));
  if (rangeBad) reasons.push('nilai di luar rentang');
  let status = 'VALID';
  const missing = reasons.some(x=>x.includes('kosong'));
  const parseBad = reasons.some(x=>x.includes('tidak valid'));
  const catBad = reasons.some(x=>x.includes('tidak dikenal'));
  if (missing) status = 'DATA_INCOMPLETE';
  else if (parseBad || rangeBad || catBad) status = 'INVALID';
  // honor explicit status only if consistent? we'll keep computed status as source of truth for safety
  return { status, alasan: reasons.length? reasons.join('; ') : 'ok', lokasi, risiko };
}

function normalizeRow(raw) {
  const v = validateRecord(raw);
  return {
    id: toInt(raw.id).ok ? toInt(raw.id).val : trim(raw.id),
    nama_lokasi: trim(raw.nama_lokasi),
    konsentrasi_a: toNum(raw.konsentrasi_a).ok ? toNum(raw.konsentrasi_a).val : NaN,
    konsentrasi_b: toNum(raw.konsentrasi_b).ok ? toNum(raw.konsentrasi_b).val : NaN,
    lokasi_kategori: v.lokasi,
    durasi_paparan_jam: toNum(raw.durasi_paparan_jam).ok ? toNum(raw.durasi_paparan_jam).val : NaN,
    indeks_paparan_gabungan: toNum(raw.indeks_paparan_gabungan).ok ? toNum(raw.indeks_paparan_gabungan).val : NaN,
    kategori_risiko: v.risiko,
    kelompok_rentan: toInt(raw.kelompok_rentan).ok ? toInt(raw.kelompok_rentan).val : NaN,
    status: v.status,
    data_origin: trim(raw.data_origin),
    seed: toInt(raw.seed).ok ? toInt(raw.seed).val : trim(raw.seed),
    alasan: v.alasan
  };
}

function normUrgency(x, minv, maxv){ if (Math.abs(maxv-minv) < 1e-12) return 50.0; return 100.0*(x-minv)/(maxv-minv); }
function scoreLokasi(l){ return ({jalan:75, industri:100, permukiman:60, taman:25})[l] ?? 0; }
function scoreRisiko(r){ return ({'sangat rendah':0, rendah:25, sedang:50, tinggi:75, 'sangat tinggi':100})[r] ?? 0; }

function computeRanking(validRows) {
  if (validRows.length === 0) return { rows: [], comparisons:0, swaps:0, minmax:{} };
  const A=validRows.map(r=>r.konsentrasi_a), B=validRows.map(r=>r.konsentrasi_b), D=validRows.map(r=>r.durasi_paparan_jam), R=validRows.map(r=>r.kelompok_rentan);
  const minA=Math.min(...A), maxA=Math.max(...A), minB=Math.min(...B), maxB=Math.max(...B), minD=Math.min(...D), maxD=Math.max(...D), minR=Math.min(...R), maxR=Math.max(...R);
  const rows = validRows.map(r => {
    const skorA = normUrgency(r.konsentrasi_a, minA, maxA);
    const skorB = normUrgency(r.konsentrasi_b, minB, maxB);
    const skorLokasi = scoreLokasi(r.lokasi_kategori);
    const skorDurasi = normUrgency(r.durasi_paparan_jam, minD, maxD);
    const skorPaparan = 0.5*((skorA+skorB)/2.0) + 0.5*skorDurasi;
    const skorRisiko = scoreRisiko(r.kategori_risiko);
    const skorRentan = normUrgency(r.kelompok_rentan, minR, maxR);
    const m1 = 0.50*skorA + 0.30*skorB + 0.20*skorLokasi;
    const m2 = 0.40*skorPaparan + 0.35*skorRisiko + 0.25*skorRentan;
    const s = 0.50*m1 + 0.50*m2;
    return {...r, skorA, skorB, skorLokasi, skorDurasi, skorPaparan, skorRisiko, skorRentan, m1, m2, s};
  });
  // selection sort manual (desc S, desc M1, asc ID)
  let comparisons=0, swaps=0;
  for (let i=0;i<rows.length-1;i++) {
    let best=i;
    for (let j=i+1;j<rows.length;j++) {
      comparisons++;
      const a=rows[j], bBest=rows[best];
      let better=false;
      if (a.s>bBest.s) better=true;
      else if (Math.abs(a.s-bBest.s)<1e-9){ if (a.m1>bBest.m1) better=true; else if (Math.abs(a.m1-bBest.m1)<1e-9 && a.id<bBest.id) better=true; }
      if (better) best=j;
    }
    if (best!==i){ const tmp=rows[i]; rows[i]=rows[best]; rows[best]=tmp; swaps++; }
  }
  return { rows, comparisons, swaps, minmax:{minA,maxA,minB,maxB,minD,maxD,minR,maxR} };
}

function renderSummary() {
  const valid = rows.filter(r=>r.status==='VALID').length;
  const incomplete = rows.filter(r=>r.status==='DATA_INCOMPLETE').length;
  const invalid = rows.filter(r=>r.status==='INVALID').length;
  const rank = computeRanking(rows.filter(r=>r.status==='VALID'));
  const top = rank.rows[0];
  $('summary').innerHTML = `
    <div class="stat"><b>${rows.length}</b><span>Total record</span></div>
    <div class="stat"><b>${valid}</b><span>VALID (diranking)</span></div>
    <div class="stat"><b>${incomplete}</b><span>DATA_INCOMPLETE</span></div>
    <div class="stat"><b>${invalid}</b><span>INVALID</span></div>
    <div class="stat" style="grid-column:1/-1"><b>${top?fmt2(top.s):'-'}</b><span>Top S: ${top?`${escapeHtml(top.nama_lokasi)} (ID ${top.id})`:'-'}</span></div>`;
  return rank;
}

function statusClass(s){ if(s==='VALID') return 'ok'; if(s==='DATA_INCOMPLETE') return 'warnText'; return 'bad'; }

function getFilteredRows() {
  const qStatus = $('qStatus').value;
  let out = rows.slice();
  if (qStatus !== 'ALL') out = out.filter(r=>r.status===qStatus);
  // sort
  const k = sortState.key; const asc = sortState.asc;
  out.sort((a,b)=>{
    let va=a[k], vb=b[k];
    if (typeof va === 'string') { va=va.toLowerCase(); vb=String(vb).toLowerCase(); return asc? va.localeCompare(vb): vb.localeCompare(va); }
    if (Number.isNaN(va) && Number.isNaN(vb)) return 0;
    if (Number.isNaN(va)) return 1; if (Number.isNaN(vb)) return -1;
    return asc ? (va-vb) : (vb-va);
  });
  return out;
}

function renderTable() {
  const cols = ['id','nama_lokasi','konsentrasi_a','konsentrasi_b','lokasi_kategori','durasi_paparan_jam','indeks_paparan_gabungan','kategori_risiko','kelompok_rentan','status','data_origin','seed'];
  const out = getFilteredRows();
  let html = '<thead><tr>' + cols.map(c=>`<th data-k="${c}">${c}${sortState.key===c?(sortState.asc?' ▲':' ▼'):''}</th>`).join('') + '<th>alasan</th></tr></thead><tbody>';
  for (const r of out) {
    html += '<tr>' + cols.map(c=>{
      let v = r[c];
      if (typeof v === 'number' && !Number.isInteger(v)) v = fmt2(v);
      if (c==='status') return `<td class="${statusClass(r.status)}">${escapeHtml(String(v))}</td>`;
      return `<td>${escapeHtml(String(v))}</td>`;
    }).join('') + `<td>${escapeHtml(r.alasan||'')}</td></tr>`;
  }
  html += '</tbody>';
  $('dataTable').innerHTML = html;
  $('dataTable').querySelectorAll('th[data-k]').forEach(th=>{
    th.onclick = () => { const k=th.dataset.k; if(sortState.key===k) sortState.asc=!sortState.asc; else {sortState.key=k; sortState.asc=true;} renderTable(); };
  });
}

function renderRanking(rank) {
  const safeRank = (rank && Array.isArray(rank.rows)) ? rank : computeRanking(rows.filter(r=>r.status==='VALID'));
  const cols = ['rank','id','nama_lokasi','skorA','skorB','skorLokasi','skorDurasi','skorPaparan','skorRisiko','skorRentan','m1','m2','s'];
  let html = '<thead><tr>'+cols.map(c=>`<th>${c}</th>`).join('')+'</tr></thead><tbody>';
  safeRank.rows.forEach((r,i)=>{
    html += '<tr>' + [`${i+1}`, r.id, escapeHtml(r.nama_lokasi), fmt2(r.skorA),fmt2(r.skorB),fmt2(r.skorLokasi),fmt2(r.skorDurasi),fmt2(r.skorPaparan),fmt2(r.skorRisiko),fmt2(r.skorRentan),fmt2(r.m1),fmt2(r.m2),fmt2(r.s)].map(v=>`<td>${v}</td>`).join('') + '</tr>';
  });
  html += '</tbody>';
  $('rankTable').innerHTML = html;
  const info = $('rankInfo');
  if (info) info.textContent = `Tie-break: S desc, M1 desc, ID asc. Comparisons=${safeRank.comparisons}, swaps=${safeRank.swaps} (Selection Sort manual JS).`;
  const excl = rows.filter(r=>r.status!=='VALID');
  if (excl.length>0) {
    $('rankTable').insertAdjacentHTML('afterend', `<p class="muted small">Dikeluarkan dari ranking: ${excl.map(r=>`ID ${r.id} (${r.status}: ${escapeHtml(r.alasan)})`).join(' | ')}</p>`);
  }
}

function refresh() {
  // remove old exclusion note
  const old = $('rankTable').parentElement.querySelectorAll('p.muted.small');
  old.forEach(p=>{ if(p.textContent.startsWith('Dikeluarkan dari ranking')) p.remove(); });
  // recompute status for all rows
  rows = rows.map(r => normalizeRow(r));
  const rank = renderSummary();
  renderTable();
  renderRanking(rank);
}

async function loadDefault() {
  const res = await fetch(DATA_URL);
  if (!res.ok) throw new Error('Gagal memuat ' + DATA_URL + ' ('+res.status+')');
  const text = await res.text();
  baseRows = parseCSV(text).map(normalizeRow);
  rows = baseRows.map(r=>({...r}));
  $('formMsg').textContent = 'Dataset dimuat dari ' + DATA_URL;
  refresh();
}

function findByIdLinear(id) {
  let visited=0;
  for (const r of rows) { visited++; if (Number(r.id) === Number(id)) return {found:r, visited}; }
  return {found:null, visited};
}
function findByNamaLinear(nama) {
  let visited=0;
  for (const r of rows) { visited++; if (r.nama_lokasi === nama) return {found:r, visited}; }
  return {found:null, visited};
}

function upsertFromForm(e){
  e.preventDefault();
  const fd = new FormData(e.target);
  const raw = Object.fromEntries(fd.entries());
  // handle index calculation if empty
  if (trim(raw.indeks_paparan_gabungan) === '') {
    // compute using current VALID context approximation: use row's own normalized against current valid set after insertion? easier compute from current minmax incl this row if valid
    // We'll compute after building candidate list.
    raw.indeks_paparan_gabungan = '0';
    raw.__autoIndex = true;
  }
  raw.data_origin = 'SYNTHETIC';
  raw.seed = raw.seed || '42';
  const candidate = normalizeRow(raw);
  // if auto index and candidate looks numeric-complete, compute index from all VALID including candidate
  if (raw.__autoIndex) {
    const temp = rows.filter(r=>r.id !== candidate.id).map(r=>({...r}));
    temp.push(candidate);
    const valid = temp.filter(r=>r.status==='VALID');
    if (valid.length>0 && isFinite(candidate.konsentrasi_a) && isFinite(candidate.konsentrasi_b) && isFinite(candidate.durasi_paparan_jam)) {
      const A=valid.map(r=>r.konsentrasi_a), B=valid.map(r=>r.konsentrasi_b), D=valid.map(r=>r.durasi_paparan_jam);
      const sA=normUrgency(candidate.konsentrasi_a,Math.min(...A),Math.max(...A));
      const sB=normUrgency(candidate.konsentrasi_b,Math.min(...B),Math.max(...B));
      const sD=normUrgency(candidate.durasi_paparan_jam,Math.min(...D),Math.max(...D));
      candidate.indeks_paparan_gabungan = 0.5*((sA+sB)/2.0) + 0.5*sD;
      // revalidate not necessary for index range but keep
    }
  }
  if (!Number.isInteger(Number(candidate.id)) || Number(candidate.id) <= 0) { $('formMsg').textContent='ID harus integer positif.'; return; }
  if (!candidate.nama_lokasi) { $('formMsg').textContent='Nama lokasi wajib.'; return; }
  const idx = rows.findIndex(r=>Number(r.id)===Number(candidate.id));
  if (idx >= 0) rows[idx]=candidate; else rows.push(candidate);
  $('formMsg').textContent = (idx>=0?'Update':'Tambah') + ' ID '+candidate.id+' ('+candidate.status+': '+candidate.alasan+').';
  refresh();
}

function deleteById() {
  const id = Number(new FormData($('form')).get('id'));
  if (!Number.isInteger(id) || id<=0) { $('formMsg').textContent='Masukkan ID valid untuk hapus.'; return; }
  const idx = rows.findIndex(r=>Number(r.id)===id);
  if (idx < 0) { $('formMsg').textContent='ID tidak ditemukan: '+id; return; }
  rows.splice(idx,1);
  $('formMsg').textContent='Terhapus ID '+id+'.';
  refresh();
}

function wire() {
  $('btnLoad').onclick = () => loadDefault().catch(e=>{$('formMsg').textContent=e.message;});
  $('btnReset').onclick = () => { rows = baseRows.map(r=>({...r})); $('formMsg').textContent='Reset ke dataset asli.'; refresh(); };
  $('fileCsv').onchange = async (e) => {
    const f = e.target.files[0]; if(!f) return;
    const text = await f.text();
    rows = parseCSV(text).map(normalizeRow);
    $('formMsg').textContent = 'Muat CSV lokal: '+f.name+' ('+rows.length+' baris data).';
    refresh();
  };
  $('btnFindId').onclick = () => {
    const id = Number($('qId').value);
    const r = findByIdLinear(id);
    $('searchInfo').textContent = r.found ? `Linear Search ID: ditemukan ID ${r.found.id} (${r.found.nama_lokasi}, ${r.found.status}) setelah visited=${r.visited}.` : `Linear Search ID: tidak ditemukan (visited=${r.visited}).`;
  };
  $('btnFindNama').onclick = () => {
    const nama = trim($('qNama').value);
    const r = findByNamaLinear(nama);
    $('searchInfo').textContent = r.found ? `Linear Search nama: ditemukan ID ${r.found.id} (${r.found.nama_lokasi}) setelah visited=${r.visited}.` : `Linear Search nama: tidak ditemukan (visited=${r.visited}).`;
  };
  $('qStatus').onchange = () => renderTable();
  $('form').onsubmit = upsertFromForm;
  $('btnDelete').onclick = deleteById;
  $('btnClear').onclick = () => { $('form').reset(); $('formMsg').textContent='Form dibersihkan.'; };
}

wire();
loadDefault().catch(err => { $('meta').textContent = 'Gagal memuat dataset. Jalankan via server lokal/GitHub Pages. Detail: '+err.message; console.error(err); });
