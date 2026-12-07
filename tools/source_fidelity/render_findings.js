const fs=require('fs');
function makePdf(source){
const pages=source.trim().split('\n===\n'), objects=['','<< /Type /Catalog /Pages 2 0 R >>','','<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>','<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica-Bold >>'];
const esc=s=>s.replace(/\\/g,'\\\\').replace(/\(/g,'\\(').replace(/\)/g,'\\)');
const wrap=(s,n)=>{let out=[],line='';for(const word of s.split(/\s+/)){if(line&&line.length+word.length+1>n){out.push(line);line=word}else line+=(line?' ':'')+word}if(line)out.push(line);return out};
for(let i=0;i<pages.length;i++){
let [head,...lines]=pages[i].split('\n');let stream='0.09 0.18 0.28 rg 0 724 612 68 re f\n';
const txt=(s,x,y,size,bold,color)=>{stream+=`${color} rg BT /F${bold?2:1} ${size} Tf 1 0 0 1 ${x} ${y} Tm (${esc(s)}) Tj ET\n`};
txt('7427 HARDWARE CONTRACT   /   SIGNIFICANT FINDINGS',43,767,9,true,'0.66 0.82 0.88');txt(head,43,739,20,true,'1 1 1');let y=700;
for(let line of lines){if(!line.trim())continue;if(line.startsWith('# ')){y-=8;txt(line.slice(2),43,y,12,true,'0.09 0.30 0.40');y-=17}else if(line.startsWith('@ ')){y-=4;for(const s of wrap(line.slice(2),94)){txt(s,43,y,9,false,'0.32 0.38 0.43');y-=12}}else{for(const s of wrap(line,90)){txt(s,43,y,10.5,false,'0.13 0.18 0.22');y-=14}y-=4}}
if(y<52)throw Error('Page overflow '+(i+1)+' y='+y);
stream+='0.80 0.85 0.88 RG 43 43 m 569 43 l S\n';txt('BMHM $31  |  Initial issue 2026-12-06  |  Scoped evidence',43,28,9,false,'0.32 0.38 0.43');txt(`${i+1} / ${pages.length}`,535,28,9,true,'0.09 0.30 0.40');
const p=objects.length;objects.push(`<< /Type /Page /Parent 2 0 R /MediaBox [0 0 612 792] /Resources << /Font << /F1 3 0 R /F2 4 0 R >> >> /Contents ${p+1} 0 R >>`,`<< /Length ${stream.length} >>\nstream\n${stream}endstream`);
}
objects[2]=`<< /Type /Pages /Count ${pages.length} /Kids [${pages.map((_,i)=>`${5+i*2} 0 R`).join(' ')}] >>`;
let pdf='%PDF-1.4\n', offsets=[0];for(let i=1;i<objects.length;i++){offsets.push(pdf.length);pdf+=`${i} 0 obj\n${objects[i]}\nendobj\n`}const x=pdf.length;pdf+=`xref\n0 ${objects.length}\n0000000000 65535 f \n${offsets.slice(1).map(n=>String(n).padStart(10,'0')+' 00000 n \n').join('')}trailer\n<< /Size ${objects.length} /Root 1 0 R >>\nstartxref\n${x}\n%%EOF\n`;if(/[^\x00-\x7F]/.test(pdf))throw Error('Non ASCII');return pdf;
}
fs.writeFileSync(process.argv[3],makePdf(fs.readFileSync(process.argv[2],'utf8')));
