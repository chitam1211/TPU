"""RTL vs netlist hierarchy of rv32if_xif_soc (which RTL instances survive synthesis).

Builds the RTL instance tree from the same source set as fpga/soc_xif/tcl/build_soc_xif.tcl and
compares it with the hierarchical utilization report (utilization_hier.rpt) of one or more Vivado
runs. Writes an HTML report (print it to PDF with a browser, e.g. msedge --headless --print-to-pdf).

  python scripts/soc_xif_hier_report.py out.html "100 MHz=reports/.../utilization_hier.rpt" ["111 MHz=..."]
"""
import datetime, glob, html, os, re, sys

KLTN = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 'system_wrapper/system_i/rvm/inst'


def rtl(*p):
    return os.path.join(KLTN, 'rtl', *p)


def source_files():
    v = [f for f in sorted(glob.glob(rtl('core_if_xif', '*.v'))) if os.path.basename(f) != 'Microprocessor.v']
    v += [rtl('core_matrix_xif', 'halt_detect.v'), rtl('core_matrix_xif', 'rv32if_xif_soc.v')]
    sv = [rtl('core_if_xif', 'cvxif_pkg.sv')]
    for f in sorted(glob.glob(rtl('matrix_if', '*.sv'))):
        x = rtl('matrix_if_xif', os.path.basename(f))
        sv.append(x if os.path.exists(x) else f)
    sv += [rtl('core_if_xif', 'matrix_xif_adapter.sv'), rtl('core_matrix_xif', 'matrix_xif_coproc.sv'),
           rtl('core_matrix_xif', 'core_matrix_xif.sv')]
    return v + sv


def parse_modules():
    mods = {}
    for f in source_files():
        t = open(f, encoding='utf-8', errors='replace').read()
        t = re.sub(r'//[^\n]*', '', re.sub(r'/\*.*?\*/', ' ', t, flags=re.S))
        for m in re.finditer(r'\bmodule\s+(\w+)(.*?)\bendmodule\b', t, re.S):
            body = m.group(2)
            mods[m.group(1)] = dict(body=body, file=os.path.relpath(f, KLTN).replace('\\', '/'),
                                    seq=bool(re.search(r'\bposedge\b|\bnegedge\b', body)))
    for d in mods.values():
        d['kids'] = [(i, c) for c, i in re.findall(
            r'\b(\w+)\s*(?:#\s*\((?:[^()]|\([^()]*\))*\))?\s*(\w+)\s*(?:\[[^\]]*\])?\s*\(', d['body']) if c in mods]
    return mods


def parse_rpt(path):
    net, stack = {}, []
    for line in open(path, encoding='utf-8', errors='replace'):
        c = line.split('|')
        if len(c) < 12 or not c[1].strip() or c[1].strip().startswith('('):
            continue
        ind, name = len(c[1]) - len(c[1].lstrip()), c[1].strip()
        try:
            vals = dict(module=c[2].strip(), lut=int(c[3]), ff=int(c[7]), b36=int(c[8]), dsp=int(c[11]))
        except ValueError:
            continue
        while stack and stack[-1][0] >= ind:
            stack.pop()
        stack.append((ind, name))
        net['/'.join(n for _, n in stack)] = vals
    return net


def rpt_header(path):
    info = {}
    for line in open(path, encoding='utf-8', errors='replace'):
        m = re.match(r'\|\s*(Date|Design State|Device)\s*:\s*(.*)', line)
        if m:
            info[m.group(1)] = m.group(2).strip()
    return info


def output_ports(mods, mod):
    """Output port names of a module (ANSI or non-ANSI header)."""
    body = mods[mod]['body']
    names = []
    for grp in re.findall(r'\boutput\b\s*(?:wire|reg|logic)?\s*(?:signed)?\s*(?:\[[^\]]*\])?\s*([\w\s,]+?)'
                          r'(?=[;)]|\binput\b|\boutput\b|\n\s*\w+\s*\[)', body):
        names += [n for n in re.split(r'[\s,]+', grp.strip()) if n and n not in ('wire', 'reg', 'logic', 'signed')]
    return names


def connections(mods, parent, inst):
    """{port: expression} of instance <inst> in module <parent> (named connections)."""
    m = re.search(r'\b\w+\s*(?:#\s*\((?:[^()]|\([^()]*\))*\))?\s*' + re.escape(inst) +
                  r'\s*(?:\[[^\]]*\])?\s*\(((?:[^()]|\([^()]*\))*)\)\s*;', mods[parent]['body'])
    return dict(re.findall(r'\.(\w+)\s*\(\s*([^()]*?)\s*\)', m.group(1))) if m else {}


def flattened(mods, net):
    """[(path, module, parent module, [output nets in the parent])] of the RTL instances missing in net."""
    res = []
    def walk(path, mod, parent):
        if parent and not net.get(BASE + path):
            c = connections(mods, parent, path.split('/')[-1])
            sigs = [re.sub(r'\[.*', '', c[p]) for p in output_ports(mods, mod) if re.match(r'^\w+(\[.*\])?$', c.get(p, ''))]
            res.append((path, mod, parent, list(dict.fromkeys(sigs))))
        for i, cm in mods[mod]['kids']:
            walk(path + '/' + i, cm, mod)
    walk('', 'rv32if_xif_soc', None)
    return res


def parse_trace(path):
    """flatten_trace_soc_xif.tcl output -> {inst: {'net': [...], 'nonet': [...], 'cone': [...]}}"""
    tr, meta = {}, []
    for line in open(path, encoding='utf-8', errors='replace'):
        f = line.split()
        if not f:
            continue
        if f[0] == '#':
            meta.append(line[1:].strip()); continue
        d = tr.setdefault(f[1], dict(net=[], nonet=[], cone=[]))
        if f[0] == 'NET':
            d['net'].append(dict(sig=f[2], bits=int(f[3]), where=f[4], kinds=f[5]))
        elif f[0] == 'NONET':
            d['nonet'].append(f[2])
        elif f[0] == 'CONE':
            d['cone'].append(dict(hier=f[2], lut=int(f[3]), carry=int(f[4]), muxf=int(f[5]), seq=int(f[6])))
    return tr, meta


def esc(s):
    return html.escape(str(s))


def short(h):
    """inst/u_cm/u_core/u_executepipeline -> u_core/u_executepipeline (hierarchy names in the trace)."""
    h = re.sub(r'^(system_i/rvm/)?inst(/u_cm)?/?', '', h)
    return h or 'rv32if_xif_soc'


def section_where(rows, mods, opt):
    """Section 7: where did the logic of the flattened instances go."""
    h = ['<h2 style="page-break-before: always">7. Logic của khối bị flatten đã đi đâu</h2>']
    h.append('<p>Netlist không ghi khối nào đã nhận logic của khối bị làm phẳng: phần lớn ô logic được đặt tên lại theo thanh ghi '
             'hoặc net mà nó điều khiển (ví dụ <code>address_out[10]_i_2</code>), nên không tìm được bằng tên module. '
             'Hai phép đo dưới đây bổ sung cho nhau.</p>')
    lost = [r for r in rows if not r['nets'][0]]

    if 'trace' in opt:
        tr, meta = parse_trace(opt['trace'])
        ck = next((m for m in meta if m.startswith('checkpoint')), '')
        ck = os.path.relpath(ck.split(' ', 1)[1], KLTN).replace('\\', '/') if ' ' in ck else '?'
        h.append('<h3>7a. Truy vết theo net trong netlist sau synth</h3>')
        h.append(f'<p class="note">Script <code>fpga/soc_xif/tcl/flatten_trace_soc_xif.tcl</code> trên checkpoint '
                 f'<code>{esc(ck)}</code>. Với mỗi khối bị làm phẳng: lấy các net mà cổng ra của nó điều khiển trong RTL, '
                 'tìm net cùng tên (đúng đường dẫn RTL) trong netlist, ghi hierarchy chứa ô điều khiển net đó, rồi đi ngược '
                 'nón logic tổ hợp đến thanh ghi gần nhất và đếm LUT theo hierarchy. Nón logic có thể gồm cả logic của khối '
                 'kế bên (ví dụ mux forwarding), nên số LUT là cận trên.</p>')
        h.append('<table class="t"><thead><tr><th>Khối bị flatten</th><th>Net RTL còn trong netlist</th>'
                 '<th>Ô điều khiển net nằm ở</th><th>Nón logic tổ hợp (LUT theo hierarchy)</th></tr></thead><tbody>')
        for r in lost:
            d = tr.get(r['path'], dict(net=[], nonet=[], cone=[]))
            found = ', '.join(f'<code>{esc(n["sig"])}</code>' + (f' [{n["bits"]} bit]' if n['bits'] > 1 else '')
                              for n in d['net']) or '<i>không còn net nào mang tên RTL</i>'
            drv = {}
            for n in d['net']:
                for kv in n['kinds'].split(','):
                    if ':' in kv:
                        k, v = kv.rsplit(':', 1); drv[short(k)] = drv.get(short(k), 0) + int(v)
            drv_s = ', '.join(f'<code>{esc(k)}</code> ({v})' for k, v in sorted(drv.items(), key=lambda x: -x[1])) or '–'
            cone = sorted((c for c in d['cone'] if c['lut'] or c['carry']), key=lambda c: -c['lut'])
            cone_s = ', '.join(f'<code>{esc(short(c["hier"]))}</code> {c["lut"]}' + (f' (+{c["carry"]} CARRY8)' if c['carry'] else '')
                               for c in cone) or '–'
            nn = len(d['nonet'])
            if d['net'] and nn:
                found += f' <span class="note">({nn} net khác không còn)</span>'
            h.append(f'<tr><td><code>{esc(r["inst"])}</code><br><span class="note">{esc(r["mod"])}</span></td>'
                     f'<td>{found}</td><td>{drv_s}</td><td>{cone_s}</td></tr>')
        h.append('</tbody></table>')

    if 'none' in opt and 'rebuilt' in opt:
        def load(p):
            net = parse_rpt(p)
            top = next(iter(net)).split('/')[0]
            return {k[len(top):]: v for k, v in net.items()}, top
        nn, top = load(opt['none'])
        rb, _ = load(opt['rebuilt'])
        h.append('<h3>7b. Đối chứng: tổng hợp lại với <code>flatten_hierarchy none</code></h3>')
        h.append('<p class="note">Script <code>fpga/soc_xif/tcl/synth_hier_soc_xif.tcl</code>: tổng hợp out-of-context riêng '
                 f'<code>{esc(top)}</code> (cùng nguồn RTL, IMEM 16 KB / DMEM 64 KB) hai lần, chỉ khác '
                 '<code>flatten_hierarchy</code>. Với <code>none</code>, mỗi module giữ đúng logic của nó, nên cột "none" là kích '
                 'thước riêng của khối; cột "rebuilt" là chế độ mặc định của bản dựng chính. Khối có LUT tăng ở "rebuilt" là khối '
                 'đã nhận logic từ khối bên cạnh. Số liệu sau synth (chưa route), chỉ phần core.</p>')
        h.append('<table class="t"><thead><tr><th>Instance</th><th>Module</th><th>Trạng thái (rebuilt)</th>'
                 '<th class="n">LUT none</th><th class="n">LUT rebuilt</th><th class="n">Chênh lệch</th>'
                 '<th class="n">Logic riêng none</th><th class="n">Logic riêng rebuilt</th></tr></thead><tbody>')
        byp = {r['path']: r for r in rows}
        def own(net, r):
            v = net.get(r['path'])
            if not v:
                return None
            return max(0, v['lut'] - sum(net[rows[j]['path']]['lut'] for j in r['kids'] if rows[j]['path'] in net))
        for r in rows:
            if not r['path'].startswith('/u_cm/u_core'):
                continue
            a, b = nn.get(r['path']), rb.get(r['path'])
            cls = '' if b else ' class="lost"'
            st = '<span class="tag k">GIỮ</span>' if b else '<span class="tag l">FLATTEN</span>'
            diff = (b['lut'] if b else 0) - (a['lut'] if a else 0)
            oa, ob = own(nn, r), own(rb, r)
            pad = 'padding-left:%dpx' % (5 + 12 * (r['depth'] - 2))
            h.append(f'<tr{cls}><td style="{pad}"><code>{esc(r["inst"])}</code></td><td><code>{esc(r["mod"])}</code></td>'
                     f'<td>{st}</td><td class="n">{a["lut"]:,}</td>' if a else
                     f'<tr{cls}><td style="{pad}"><code>{esc(r["inst"])}</code></td><td><code>{esc(r["mod"])}</code></td>'
                     f'<td>{st}</td><td class="n">–</td>')
            h[-1] += (f'<td class="n">{b["lut"]:,}</td>' if b else '<td class="n">–</td>')
            h[-1] += f'<td class="n">{diff:+,}</td>'
            h[-1] += f'<td class="n">{"–" if oa is None else f"{oa:,}"}</td><td class="n">{"–" if ob is None else f"{ob:,}"}</td></tr>'
        h.append('</tbody></table>')

        # summary: which kept blocks took logic, which flattened blocks gave it, which had none at all
        core = [r for r in rows if r['path'].startswith('/u_cm/u_core')]
        gain = sorted((((own(rb, r) or 0) - (own(nn, r) or 0), r) for r in core
                       if rb.get(r['path']) and nn.get(r['path'])), key=lambda x: -x[0])
        gain = [(g, r) for g, r in gain if g >= 50]
        shrink = [(own(nn, r), own(rb, r), r) for r in core if rb.get(r['path']) and nn.get(r['path'])
                  and (own(nn, r) or 0) - (own(rb, r) or 0) >= 50]
        gone = [(own(nn, r), r) for r in core if not rb.get(r['path']) and nn.get(r['path'])]
        empty = [r for r in core if not rb.get(r['path']) and not nn.get(r['path'])]
        h.append('<h3>7c. Kết luận</h3><ul>')
        if gain:
            h.append('<li><b>Khối nhận thêm logic</b> (logic riêng ở rebuilt lớn hơn ở none): ' + ', '.join(
                f'<code>{esc(r["inst"])}</code> {own(nn, r):,} → {own(rb, r):,} LUT (+{g:,})' for g, r in gain) + '.</li>')
        if shrink:
            h.append('<li><b>Khối còn ranh giới nhưng bị rút logic</b>: ' + ', '.join(
                f'<code>{esc(r["inst"])}</code> {a:,} → {b:,} LUT' for a, b, r in shrink) +
                '. Với <code>u_core</code>, "logic riêng" là phần viết thẳng trong <code>Core.v</code> (mux forwarding, '
                'chọn kết quả, điều khiển stall), không thuộc module con nào.</li>')
        if gone:
            h.append('<li><b>Khối bị làm phẳng và kích thước riêng của chúng</b> (theo none): ' + ', '.join(
                f'<code>{esc(r["inst"])}</code> {o:,}' for o, r in gone) +
                f' LUT, tổng {sum(o for o, _ in gone):,} LUT.</li>')
        if empty:
            h.append('<li><b>Không có ô nào ngay cả khi không làm phẳng</b>: ' + ', '.join(
                f'<code>{esc(r["inst"])}</code> ({esc(r["mod"])})' for r in empty) +
                '. Đây không phải do tối ưu xuyên ranh giới: module chỉ là nối dây (ví dụ <code>immediategen</code> '
                'chỉ ghép các bit của lệnh), hoặc đầu ra của nó không được dùng ở đâu nên synthesis xóa luôn '
                '(<code>u_branch0</code>: <code>branch_result</code> của <code>decode_pipe</code> để trống trong '
                '<code>Core.v</code>, so sánh rẽ nhánh thật nằm ở <code>u_branch_execute</code>).</li>')
        tn, tr_ = nn[''], rb['']
        h.append(f'<li>Toàn bộ <code>{esc(top)}</code>: none {tn["lut"]:,} LUT / {tn["ff"]:,} FF, rebuilt '
                 f'{tr_["lut"]:,} LUT / {tr_["ff"]:,} FF. Chênh lệch nhỏ: với thiết kế này, việc làm phẳng chủ yếu '
                 'dời logic giữa các khối chứ không làm mạch nhỏ đi đáng kể.</li>')
        h.append('<li>Ghép với 7a: logic giải mã (control unit, fp_decode, mux toán hạng) chuyển vào thanh ghi ID/EX '
                 '<code>u_decodepipeline</code>; ALU, so sánh FP, fp_misc và căn chỉnh load/store '
                 '(<code>memory_stage</code>) chuyển vào thanh ghi EX/MEM <code>u_executepipeline</code>. Cách giải thích '
                 'hợp lý nhất (Vivado không ghi lý do): LUT cuối của nón logic được gộp với logic chọn dữ liệu (stall, bubble, '
                 'reset) ngay trước FF của thanh ghi pipeline, nên được gán về hierarchy của thanh ghi đó, kéo theo phần còn '
                 'lại của nón.</li></ul>')
    return h


def spec_main(rpt, out):
    mods = parse_modules()
    with open(out, 'w', encoding='utf-8') as f:
        f.write('# flattened RTL instances of rv32if_xif_soc and the nets their outputs drive in the parent\n')
        for path, mod, parent, sigs in flattened(mods, parse_rpt(rpt)):
            f.write(f'{path} {" ".join(sigs)}\n')
    print(f'{out}: spec written')


def main():
    if sys.argv[1] == 'spec':
        return spec_main(sys.argv[2], sys.argv[3])
    opt, pos, a = {}, [], sys.argv[1:]
    while a:
        if a[0] in ('--trace', '--none', '--rebuilt'):
            opt[a[0][2:]] = a[1]; a = a[2:]
        else:
            pos.append(a.pop(0))
    out, runs = pos[0], []
    for a in pos[1:]:
        label, path = a.split('=', 1)
        runs.append((label, path, parse_rpt(path), rpt_header(path)))
    mods = parse_modules()

    rows = []
    def walk(path, inst, mod, depth):
        nets = [r[2].get(BASE + path) for r in runs]
        rows.append(dict(path=path, inst=inst, mod=mod, depth=depth, nets=nets, kids=[]))
        me = rows[-1]
        for i, c in mods[mod]['kids']:
            me['kids'].append(len(rows))
            walk(path + '/' + i, i, c, depth + 1)
    walk('', 'rvm/inst', 'rv32if_xif_soc', 0)

    def own(r, k):
        n = r['nets'][k]
        if not n:
            return None
        # utilization_hier.rpt totals can be a LUT or two below the sum of their children (rounding of
        # shared LUT sites), so clamp at 0
        return max(0, n['lut'] - sum(rows[j]['nets'][k]['lut'] for j in r['kids'] if rows[j]['nets'][k]))

    lost = [r for r in rows if not r['nets'][0]]
    kept = [r for r in rows if r['nets'][0]]
    same = all(bool(r['nets'][0]) == bool(n) for r in rows for n in r['nets'])
    today = datetime.date.today()

    css = """
    @page { size: A4; margin: 16mm 14mm 16mm 14mm; }
    body { font-family: 'Segoe UI', Arial, sans-serif; font-size: 10pt; color: #1b1f24; line-height: 1.45; }
    h1 { font-size: 17pt; margin: 0 0 2px 0; }
    h2 { font-size: 12.5pt; margin: 18px 0 6px 0; border-bottom: 1.5px solid #2f5d8a; padding-bottom: 2px; color: #1f3f60; }
    .sub { color: #555; margin-bottom: 10px; }
    h3 { font-size: 11pt; margin: 14px 0 4px 0; color: #1f3f60; }
    .meta { border: 1px solid #cfd8e3; background: #f4f7fb; padding: 7px 10px; border-radius: 4px; font-size: 9.2pt; }
    .meta td { padding: 1px 8px 1px 0; vertical-align: top; }
    .kpi { display: flex; gap: 10px; margin: 10px 0; }
    .kpi div { flex: 1; border: 1px solid #cfd8e3; border-radius: 4px; padding: 6px 10px; }
    .kpi b { display: block; font-size: 16pt; }
    table.t { border-collapse: collapse; width: 100%; font-size: 8.4pt; }
    table.t th { background: #2f5d8a; color: #fff; padding: 3px 5px; text-align: left; font-weight: 600; }
    table.t td { padding: 2px 5px; border-bottom: 1px solid #e3e8ef; }
    table.t tr { page-break-inside: avoid; }
    td.n { text-align: right; font-variant-numeric: tabular-nums; }
    tr.lost td { background: #fdecea; }
    .tag { font-weight: 600; font-size: 7.8pt; padding: 0 4px; border-radius: 3px; }
    .k { color: #1d6b2f; } .l { color: #b42318; }
    code { font-family: Consolas, monospace; font-size: 8.6pt; }
    .note { font-size: 8.8pt; color: #444; }
    ul { margin: 4px 0 4px 18px; padding: 0; }
    """
    h = [f'<!doctype html><html lang="vi"><head><meta charset="utf-8"><title>Hierarchy RTL và netlist</title>'
         f'<style>{css}</style></head><body>']
    h.append('<h1>So sánh hierarchy RTL và netlist: rv32if_xif_soc</h1>')
    h.append('<div class="sub">Khối nào bị làm phẳng (flatten) và khối nào giữ nguyên ranh giới sau khi tổng hợp</div>')
    h.append('<div class="meta"><table>')
    h.append(f'<tr><td><b>Ngày lập</b></td><td>{today.strftime("%d/%m/%Y")}</td></tr>')
    for label, path, _, info in runs:
        rel = os.path.relpath(path, KLTN).replace('\\', '/')
        h.append(f'<tr><td><b>Bản dựng {esc(label)}</b></td><td><code>{esc(rel)}</code><br>'
                 f'report ngày {esc(info.get("Date", "?"))}, trạng thái {esc(info.get("Design State", "?"))}</td></tr>')
    dev = runs[0][3].get('Device', 'xck26-sfvc784-2LV-c')
    h.append(f'<tr><td><b>Công cụ</b></td><td>Vivado 2022.2, chip {esc(dev)} (Kria K26 / KR260); '
             f'<code>rvm</code> tổng hợp out-of-context, <code>flatten_hierarchy</code> mặc định = <code>rebuilt</code></td></tr>')
    h.append('</table></div>')

    h.append('<div class="kpi">'
             f'<div>Instance trong RTL<b>{len(rows)}</b></div>'
             f'<div class="k">Giữ nguyên trong netlist<b>{len(kept)}</b></div>'
             f'<div class="l">Bị làm phẳng<b>{len(lost)}</b></div></div>')

    h.append('<h2>1. Kết luận</h2><ul>')
    h.append(f'<li>{len(lost)}/{len(rows)} instance RTL không còn trong netlist. '
             + ('Tất cả đều là logic tổ hợp (không có <code>posedge</code>) và đều thuộc core RV32IF.' if
                all(not mods[r['mod']]['seq'] for r in lost) else '') + '</li>')
    h.append('<li>Mọi khối có thanh ghi đều giữ ranh giới: các tầng pipeline, register file, các khối FPU, '
             'toàn bộ matrix coprocessor và các wrapper CV-X-IF.</li>')
    tiny = [r for r in kept if not mods[r['mod']]['seq'] and not r['kids'] and r['nets'][0]['lut'] < 50]
    if tiny:
        h.append('<li>Một số khối tổ hợp vẫn còn ranh giới nhưng gần như rỗng: ' +
                 ', '.join(f'<code>{esc(r["inst"])}</code> ({r["nets"][0]["lut"]} LUT)' for r in tiny) + '.</li>')
    if len(runs) > 1:
        h.append('<li>' + ('Kết quả giống hệt nhau ở mọi bản dựng trong bảng.' if same else
                           'Các bản dựng khác nhau ở một số instance, xem bảng.') + '</li>')
    h.append('<li>Giữ ranh giới chưa có nghĩa là giữ logic: Vivado vẫn tối ưu xuyên module, nên logic tổ hợp '
             'có thể bị dời sang khối bên cạnh (mục 4).</li></ul>')

    h.append('<h2>2. Vì sao có khối biến mất</h2>')
    h.append('<p>Script <code>fpga/soc_xif/tcl/build_soc_xif.tcl</code> không đặt <code>flatten_hierarchy</code>, nên '
             'Vivado dùng chế độ mặc định <code>rebuilt</code>. Log synth của <code>system_rvm_0_synth_1</code> có hai bước '
             '"Flattening Before IO Insertion" và "Rebuilding User Hierarchy": Vivado làm phẳng toàn bộ để tối ưu, '
             'xong mới dựng lại hierarchy. Khối nào còn nhận ra được ô logic của riêng nó thì được dựng lại. Khối tổ hợp nhỏ '
             'đã trộn hết vào logic của khối cha hoặc khối kế bên thì không còn ô nào để dựng, nên biến mất khỏi netlist. '
             'Các IP của block design (SmartConnect, BRAM controller, Block Memory Generator, PS, reset) được tổng hợp '
             'riêng, nên luôn giữ ranh giới.</p>')

    h.append('<h2>3. Cây instance: RTL và netlist</h2>')
    h.append('<p class="note">Thụt lề theo cây instance của RTL. "Có FF riêng": module tự có <code>always @(posedge ...)</code> '
             '(không tính module con). Cột "logic riêng" = LUT của khối trừ LUT của các khối con còn trong netlist '
             '(theo bản dựng đầu tiên). Hàng tô đỏ: instance không còn trong netlist. '
             'Số liệu tài nguyên là sau route.</p>')
    hdr = '<tr><th>Instance</th><th>Module</th><th>Có FF riêng</th><th>Trạng thái</th>'
    for label, *_ in runs:
        hdr += f'<th class="n">LUT {esc(label)}</th>'
    hdr += f'<th class="n">Logic riêng</th><th class="n">FF</th><th class="n">DSP</th><th>File RTL</th></tr>'
    h.append(f'<table class="t"><thead>{hdr}</thead><tbody>')
    for r in rows:
        n0 = r['nets'][0]
        cls = '' if n0 else ' class="lost"'
        st = '<span class="tag k">GIỮ</span>' if n0 else '<span class="tag l">FLATTEN</span>'
        pad = 'padding-left:%dpx' % (5 + 12 * r['depth'])
        cells = f'<td style="{pad}"><code>{esc(r["inst"])}</code></td><td><code>{esc(r["mod"])}</code></td>' \
                f'<td>{"có" if mods[r["mod"]]["seq"] else "không"}</td><td>{st}</td>'
        for n in r['nets']:
            cells += f'<td class="n">{n["lut"]:,}</td>' if n else '<td class="n">–</td>'
        o = own(r, 0)
        cells += (f'<td class="n">{o:,}</td><td class="n">{n0["ff"]:,}</td><td class="n">{n0["dsp"]}</td>' if n0
                  else '<td class="n">–</td><td class="n">–</td><td class="n">–</td>')
        cells += f'<td><code>{esc(mods[r["mod"]]["file"])}</code></td>'
        h.append(f'<tr{cls}>{cells}</tr>')
    h.append('</tbody></table>')

    h.append('<h2>4. Tối ưu xuyên ranh giới</h2><ul>')
    byp = {r['path']: r for r in rows}
    def lut(p): return byp[p]['nets'][0]['lut'] if byp.get(p) and byp[p]['nets'][0] else None
    d, rf, frf = lut('/u_cm/u_core/u_decodestage'), lut('/u_cm/u_core/u_decodestage/u_regfile0'), lut('/u_cm/u_core/u_decodestage/u_fp_regfile0')
    if d is not None and rf is not None and frf is not None:
        h.append(f'<li><code>u_decodestage</code> có {d:,} LUT, bằng tổng {rf:,} + {frf:,} của hai register file. Như vậy logic giải mã '
                 '(control unit, immediate gen, mux, so sánh rẽ nhánh) không còn LUT nào nằm trong khối <code>decode</code>; '
                 'nhiều khả năng đã được dời sang <code>u_decodepipeline</code>.</li>')
    a, ex, ep = lut('/u_cm/u_core/u_executestage/u_alu0'), lut('/u_cm/u_core/u_executestage'), lut('/u_cm/u_core/u_executepipeline')
    if a is not None:
        h.append(f'<li><code>u_alu0</code> còn {a} LUT, cả <code>u_executestage</code> chỉ còn {ex} LUT, trong khi '
                 f'<code>u_executepipeline</code> (thanh ghi EX/MEM) có {ep:,} LUT: logic ALU được gộp sang khối thanh ghi.</li>')
    h.append('<li>Hệ quả: số LUT theo từng module chỉ tin được với khối có thanh ghi hoặc DSP (FPU, register file, matrix). '
             'Với khối tổ hợp như ALU hay decoder thì con số không phản ánh kích thước thật.</li></ul>')

    h.append('<h2>5. Khối IP của block design</h2>')
    h.append('<table class="t"><thead><tr><th>Cell</th><th>Module</th>' +
             ''.join(f'<th class="n">LUT {esc(l)}</th>' for l, *_ in runs) +
             '<th class="n">FF</th><th class="n">BRAM36</th><th class="n">DSP</th></tr></thead><tbody>')
    top = 'system_wrapper/system_i/'
    for p, v in runs[0][2].items():
        if p.startswith(top) and '/' not in p[len(top):]:
            cells = f'<td><code>{esc(p[len(top):])}</code></td><td><code>{esc(v["module"])}</code></td>'
            for _, _, net, _ in runs:
                cells += f'<td class="n">{net[p]["lut"]:,}</td>' if p in net else '<td class="n">–</td>'
            cells += f'<td class="n">{v["ff"]:,}</td><td class="n">{v["b36"]}</td><td class="n">{v["dsp"]}</td>'
            h.append(f'<tr>{cells}</tr>')
    h.append('</tbody></table>')

    h.append('<h2>6. Nếu cần số tài nguyên chính xác cho từng khối</h2><ul>'
             '<li>Đặt <code>(* keep_hierarchy = "yes" *)</code> cho các instance cần đo (ví dụ ALU, decoder), hoặc</li>'
             '<li>tổng hợp lại với <code>flatten_hierarchy none</code> (chỉ để đo, không dùng cho bản dựng chính).</li>'
             '<li>Đổi lại, Vivado mất quyền tối ưu xuyên module nên LUT có thể tăng và Fmax có thể giảm nhẹ.</li></ul>')
    if 'trace' in opt or 'none' in opt:
        h += section_where(rows, mods, opt)
    h.append(f'<p class="note">Tạo bằng <code>scripts/soc_xif_hier_report.py</code> ngày {today.strftime("%d/%m/%Y")}.</p>')
    h.append('</body></html>')
    open(out, 'w', encoding='utf-8').write('\n'.join(h))
    print(f'{out}: {len(rows)} RTL instances, {len(kept)} kept, {len(lost)} flattened, same across runs: {same}')


if __name__ == '__main__':
    main()
