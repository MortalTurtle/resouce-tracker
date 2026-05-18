interface CoreStats {
    id: number;
    usage_percent: number;
    frequency_mhz: number;
}

interface CpuMetrics {
    usage_percent: number;
    cores_stats: CoreStats[];
    temperature_celsius: number;
    total_cores: number;
    model_name: string;
}

interface MemoryMetrics {
    total_kb: number;
    available_kb: number;
    usage_percent: number;
}

interface AllMetrics {
    cpu: CpuMetrics;
    memory: MemoryMetrics;
}

const API = 'http://localhost:8081/api/v1';

const $ = (id: string) => document.getElementById(id)!;

const fmtPct = (v: number) => v.toFixed(1) + '%';
const fmtTemp = (v: number) => v.toFixed(0) + '°C';
const fmtBytes = (kb: number) => {
    if (kb >= 1073741824) return (kb / 1073741824).toFixed(1) + ' TB';
    if (kb >= 1048576) return (kb / 1048576).toFixed(1) + ' GB';
    if (kb >= 1024) return (kb / 1024).toFixed(0) + ' MB';
    return kb.toFixed(0) + ' KB';
};
const fmtFreq = (mhz: number) =>
    mhz >= 1000 ? (mhz / 1000).toFixed(1) + ' GHz' : mhz.toFixed(0) + ' MHz';
const fmtAgo = (d: Date) => {
    const s = Math.floor((Date.now() - d.getTime()) / 1000);
    return s < 5 ? 'just now' : s < 60 ? s + 's ago' : Math.floor(s / 60) + 'm ago';
};

async function apiPing(): Promise<boolean> {
    try {
        const r = await fetch(API + '/ping', { signal: AbortSignal.timeout(2000) });
        return r.ok;
    } catch {
        return false;
    }
}

async function apiMetrics(): Promise<AllMetrics> {
    const r = await fetch(API + '/metrics');
    if (!r.ok) throw new Error('HTTP ' + r.status);
    return r.json();
}

function setConnected(on: boolean) {
    $('dot').className = 'dot ' + (on ? 'on' : 'off');
    $('conn-text').textContent = on ? 'Connected' : 'Disconnected';
}

function render(data: AllMetrics) {
    const cpu = data.cpu;
    const memory = data.memory;

    $('cpu-model').textContent = cpu.model_name + ' (' + cpu.total_cores + ' cores)';
    $('cpu-pct').textContent = fmtPct(cpu.usage_percent);

    const cpuBar = $('cpu-bar');
    cpuBar.style.width = cpu.usage_percent + '%';
    let cpuClass = 'fill cpu';
    if (cpu.usage_percent >= 90) cpuClass += ' crit';
    else if (cpu.usage_percent >= 70) cpuClass += ' warn';
    cpuBar.className = cpuClass;

    $('cpu-temp').textContent = fmtTemp(cpu.temperature_celsius);

    const coresEl = $('cores');
    if (coresEl.children.length !== cpu.cores_stats.length) {
        let html = '';
        for (let i = 0; i < cpu.cores_stats.length; i++) {
            const c = cpu.cores_stats[i];
            html += '<div class="core">';
            html += '<div class="row"><span>Core #' + c.id + '</span><span style="color:var(--muted);font-size:0.75rem">' + fmtFreq(c.frequency_mhz) + '</span></div>';
            html += '<div class="val">' + fmtPct(c.usage_percent) + '</div>';
            html += '<div class="bar"><div class="fill cpu" style="width:' + c.usage_percent + '%"></div></div>';
            html += '</div>';
        }
        coresEl.innerHTML = html;
    } else {
        for (let i = 0; i < coresEl.children.length; i++) {
        const c = cpu.cores_stats[i];
            const el = coresEl.children[i] as HTMLElement;
            const valEl = el.querySelector('.val') as HTMLElement;
            const fillEl = el.querySelector('.fill') as HTMLElement;
            const freqEl = el.querySelector('.row span:last-child') as HTMLElement;
            valEl.textContent = fmtPct(c.usage_percent);
            fillEl.style.width = c.usage_percent + '%';
            freqEl.textContent = fmtFreq(c.frequency_mhz);}
    }

    $('mem-pct').textContent = fmtPct(memory.usage_percent);

    const memBar = $('mem-bar');
    memBar.style.width = memory.usage_percent + '%';
    let memClass = 'fill mem';
    if (memory.usage_percent >= 90) memClass += ' crit';
    else if (memory.usage_percent >= 70) memClass += ' warn';
    memBar.className = memClass;

    $('mem-total').textContent = fmtBytes(memory.total_kb);
    $('mem-avail').textContent = fmtBytes(memory.available_kb);
    $('mem-used').textContent = fmtBytes(memory.total_kb - memory.available_kb);
}

let lastUpdate: Date | null = null;
let timer: number | null = null;

async function update() {
    try {
        const data = await apiMetrics();
        render(data);
        lastUpdate = new Date();
        $('updated').textContent = 'Updated: ' + fmtAgo(lastUpdate);
        setConnected(true);
    } catch (e) {
        console.error(e);
        setConnected(false);
        if (lastUpdate) {
            $('updated').textContent = 'Updated: ' + fmtAgo(lastUpdate);
        }
    }
}

function start() {
    update();
    timer = window.setInterval(update, 1000);
}

document.addEventListener('DOMContentLoaded', start);
