//
//  smartio_trigger.h
//  Cyanide
//
//  Standalone SmartIO phase-2 trigger attempt (Settings entry, no
//  exploit chain required): open the AppleSmartIO user client and call
//  its external methods, above all selector 3 (_extQueryPerf), which
//  sends OP 16 to the SmartIO ASC and copies a 0x988-byte PerfData
//  block out. The ASC-side handler for that query walks the segment
//  table (the 24A446 sentinel-entry stale-index bug, fixed by one
//  inserted instruction in 24B119). Selector 0 (_extForcePanic) is
//  never called. All results are logged unbuffered ([SMARTIO-TRIG]).
//

#import <Foundation/Foundation.h>

#ifdef __cplusplus
extern "C" {
#endif
int smartio_trigger_standalone(void);
int dekker_stress_run(void);  // bounded IOSurface/DART churn stress (research v1)
int cgpdf_shading_probe_run(void);  // CoreGraphics PDF Type5 shading crash-oracle probe (may crash app)
int wasm_probe_run(void);  // JSC WebAssembly baseline probe (NO-WASM/WASM-OK/exc)
int persist_probe_run(void);  // persistence-surface write map + LaunchDaemons list
int runner_probe_run(void);  // E5 boot/unlock trigger-store census (Shortcuts/MDM/persona prefs)
int syshost_probe_run(void);  // system-surfaces + signed-host census (SB auto-launch hosts, IconState/WebClips/installd)
int chain_build_run(void);  // clean full-sequence build (S0 voip eligibility -> S3 wasm hosting -> S4 stores; mask bit0/1/2)
int sbtweak_probe_run(void);  // SB-tweak target stage (T0 SB pid -> T2 wasm ready -> T3 fault guard; mask bit0/1/2)
int gravitylite_run(void);  // Wasm Gravity Lite payload host check + session-gated SB apply (mask bit0 GL-OK bit1 SB located bit2 SB applied)
#ifdef __cplusplus
}
#endif
