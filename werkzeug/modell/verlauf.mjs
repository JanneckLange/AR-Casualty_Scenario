// Rechenmodell des ACE-Verlaufs (Circulation + Breathing 1.5.44, Formeln aus den Skripten nachgebaut, 1-s-Schritt).
// Blutung und Gehirnschaden an der Probe vom 31.12.2026 geeicht (schritte/1_kern), der Rest ist gerechnet.
// spo2 = Schwellen fuer Herzstillstand, kritisch, instabil: ACE-Standard 65/75/85. Fehlen sie im Missionskopf, sind es 0 (Mod-Plan, Abschnitt 6).
import { pathToFileURL } from 'url';
const SVR=12.443/(80*95), R=8.3144626, T=310.15, HEM=0.0098, clamp=(x,a,b)=>Math.min(b,Math.max(a,x)), lerp=(a,b,t)=>a+(b-a)*t;
/** Blutpunkte je Sekunde bei zerstörter Zone, ohne den Faktor des Servers: 0,325 x MaxHealth der Zone (Hals 5 x, Leistenschlagader 8 x), aus den Prefabs von Spiel und ACE */
export const ZONE={Kopf:9.75,Hals:125,Brust:32.5,Bauch:32.5,Huefte:32.5,Oberarm:22.75,Unterarm:16.25,Hand:9.75,Oberschenkel:22.75,Unterschenkel:16.25,Fuss:9.75,Leiste:200};
export const blutung=(zone,zustand)=>{ if(!ZONE[zone]) throw new Error('unbekannte Zone '+zone); return ZONE[zone]*(1-zustand) };
/** Gehirnpunkte je Sekunde: eingestellt sind 0,333, die Gehirnzone nimmt Hypoxie nur mit Faktor 0,5 an (gemessen und ausgelesen, schritte/1_kern/messung.md) */
export const HIRN=.1665;
/** Schmerzstärke in ACE aus dem gesetzten Wert (0 bis 1): Schwellen 0,8 und 0,333 der Schmerzzone, gemessen in Schritt 2 */
export const schmerzStaerke=x=>1-x>.8?0:Math.min(1,x/.667);
export function lauf({schritt=.22,maxp=.85,taktN=60/.7,npc=true,sk=1.15,blut=1,rate=0,ptx=0,span=false,frei=true,schmerz=0,tempo=1,bt=null,hirn0=100,innen=0,max=7200,exp=2/3,ptxZufall=false,start=null,infusion=null,bis='tod',spo2=[65,75,85],folge=null}={}){
  let v={hr:80,co:7600,map:12.443,spo2:97.149,palv:13.3}, h=blut, st='STABIL', hirn=hirn0, arrestSeit=0, ev={}, ptxT=0;
  const merk=(k,t)=>{ if(ev[k]===undefined) ev[k]=t }, dt=1;
  for(let t=0;t<=max;t++){
    if(t===0) merk('start_'+st,0);
    if(folge) folge(t,v,h,st,hirn,ptx);
    // Kreislauf
    if(st!=='ARREST'){
      const rr=frei?Math.min(40,14.573/(1-ptx)):0; let base=80+(rr>14.573?2*(rr-14.573):0);
      if(st==='KRITISCH'&&h<0.4) base=v.hr*14.3*lerp(.5,1,h)/Math.max(6,v.map);
      const ziel=Math.max(base,80+50*schmerzStaerke(schmerz)); v.hr=lerp(v.hr,ziel,.5); v.rr=rr;
      v.co=v.hr*95*h*(span?.455:1); v.map=v.co*SVR;
    } else { v.hr=0; v.co=0; v.map=0; v.rr=0 }
    // Atmung
    const lam=clamp((clamp(v.spo2,75,97.149)-75)/(97.149-75),0,1), o2=lerp(.013,.208,lam), tid=333*(1-ptx), cap=4000*(1-ptx);
    const vent=v.rr/60*tid/cap*(19.925-v.palv); let perf=v.co/60*Math.pow(1-ptx,exp), flux=0;
    if(perf>1e-6){ const x=Math.pow(v.palv/3.6,2.7), a=x/(1+x), ven=Math.max(0,v.spo2/100-60/v.co/HEM*o2), eq=a-ven; flux=clamp(eq,-ven,Math.max(0,eq))*perf*HEM }
    const dz=frei||st==='ARREST'?dt:dt*tempo; // wie EV_Zustandsautomat: gebremst wird der ganze Takt, aber nur bei verlegtem Atemweg
    v.palv=clamp(v.palv+dz*(vent-R*T/cap*flux),0,19.925);
    v.spo2=100*clamp(v.spo2/100+dz*(flux-o2)/(.3*(3000+3000*h))/HEM,0,1);
    // Übergänge
    const test=(lo,mL,mH,b,o)=>v.hr<lo||v.hr>220||(v.map<mL&&v.hr<=mH)||h<=b||v.spo2<o;
    if(st!=='ARREST'){ const alt=st; if(test(20,5.21,30,.2,spo2[0])) st='ARREST'; else if(test(30,5.21,40,.4,spo2[1])) st='KRITISCH'; else if(test(40,7.11,80,.7,spo2[2])) st='INSTABIL'; else st='STABIL'; if(st!==alt) merk(st,t);
      if(st==='ARREST'&&bis==='arrest') return {ev,v,h,t} }
    // Blut
    h-=(Math.min(rate*sk,Math.max(20,v.co/60))+innen)*(bt??tempo)*dt/3000; if(infusion) h=Math.min(1,h+infusion/3000);
    if(h<=0){ merk('TOD',t); return {ev,v,h,t} }
    if(st==='ARREST'){ if((arrestSeit+=tempo)>10) hirn-=HIRN*tempo; if(hirn<=0){ merk('TOD',t); return {ev,v,h,t} } }
    // Pneumothorax: je Minute (Erwartungswert: ohne Spannung alle 2 min eine Stufe)
    if(ptx>0&&st!=='ARREST'){ ptxT+=tempo; const takt=span?60:taktN; if(ptxT>=takt){ ptxT-=takt; ptx=Math.min(maxp,ptx+schritt); if(ptx>=maxp){ merk('PTX_MAX',t); st='ARREST'; merk('ARREST',t); if(bis==='arrest') return {ev,v,h,t} } } }
  }
  return {ev,v,h,t:max};
}
const m=s=>s===undefined?'  –  ':`${Math.floor(s/60)}:${String(Math.round(s%60)).padStart(2,'0')}`.padStart(5);
if(process.argv[1]&&pathToFileURL(process.argv[1]).href===import.meta.url){
  const Z=z=>blutung('Oberschenkel',z);
  const F={ 'Oberschenkel leicht (80 %), Blut 100':{rate:Z(.8)}, 'Oberschenkel mittel (60 %), Blut 100':{rate:Z(.6)}, 'Oberschenkel schwer (30 %), Blut 100':{rate:Z(.3)}, 'Oberschenkel schwer, Blut 60':{rate:Z(.3),blut:.6},
    'Brust+Oberschenkel mittel, Blut 80':{rate:blutung('Brust',.6)+Z(.6),blut:.8}, 'Leistenschlagader (50 %), Blut 80':{rate:100,blut:.8}, 'Hals (50 %), Blut 80':{rate:62.5,blut:.8},
    'Pneumothorax 18 %':{ptx:.18}, 'Pneumothorax 36 %':{ptx:.36}, 'Spannungspneu 18 %':{ptx:.18,span:true}, 'Atemweg verlegt':{frei:false}, 'Atemweg verlegt, Blut 60':{frei:false,blut:.6}, 'Blut 45, keine Blutung':{blut:.45}, 'Blut 35, keine Blutung':{blut:.35}, 'Blut 30, keine Blutung':{blut:.3}, 'Blut 28, keine Blutung':{blut:.28}, 'Blut 25, keine Blutung':{blut:.25} };
  for(const tempo of [1,.5,.25,.1]){ console.log(`\n== Tempo ${tempo}\n${'Fall'.padEnd(36)} instabil bewusstlos Herzst.  Tod`); for(const [n,p] of Object.entries(F)){ const r=lauf({...p,tempo,max:20000}); console.log(n.padEnd(36),m(r.ev.INSTABIL),'  ',m(r.ev.KRITISCH),'  ',m(r.ev.ARREST),' ',m(r.ev.TOD), r.ev.TOD===undefined?` bleibt: HF ${r.v.hr.toFixed(0)}, MAD ${(r.v.map*7.5).toFixed(0)} mmHg, SpO2 ${r.v.spo2.toFixed(0)}, Blut ${(r.h*100).toFixed(0)} %`:'') } if(tempo!==1&&tempo!==.1) continue }
  console.log('\nExponent-Gegenprobe (2/3 ganzzahlig = 0):',m(lauf({ptx:.36,exp:0,max:20000}).ev.TOD),m(lauf({ptx:.36,max:20000}).ev.TOD));
}
