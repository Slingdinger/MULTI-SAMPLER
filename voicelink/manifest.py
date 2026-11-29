"""VOICE LINK -- two host commands on payload B that move a block between the ColdFire and the core's Y
memory (the DSP half of MULTI's VOICE LINK TEST).
"""
from remix.schema import Category, Claims, DspHook, DspRange, DspSection, Kind, Module

MODULE = Module(
    name="voicelink",
    key="VOICE LINK",
    kind=Kind.HYBRID,
    category=Category.REFERENCE, author="Zach",
    doc="Host commands $12 and $13 on payload B: a block from the ColdFire into the core's Y memory, and back.",
    claims=Claims(dsp_ranges=(
        DspRange("y", 0x0800, 0x160, "the voice block's first half, filled by the ColdFire's host transfer"),
        DspRange("y", 0x0A00, 0x160, "its second half"),
        DspRange("y", 0x0B60, 0xA0, "the voices' coefficients as fractions, 20 a slot"),
        DspRange("y", 0x0960, 0x5C, "the voices' filter memory, a voice's frames, a stage's coefficients, vl_in's kept a2 and a0, a slot's flags"),
    )),
    dsp=DspSection(
        asm="modules/voicelink/voicelink.asm",
        priority=23,
        payloads=frozenset({"B"}),
        tail=True,          # every stock effect kept: a record of its own after payload B's code
        hooks=(DspHook({"B": 0x24}, (0x0C0024, 0x000000), "vl_in",
                       "host command $12's vector: a block into Y"),
               DspHook({"B": 0x26}, (0x0C0026, 0x000000), "vl_out",
                       "host command $13's vector: a block out of Y"),
               DspHook({"B": 0x221}, (0x67F000, 0x00020A), "vl_mix",
                       "a track's block after the voice engine, before the amp stage: MULTI's extension voices are added"),),
    ),
)
