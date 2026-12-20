# VCV Rack module integration rules

- Give every VCV Rack module its own panel; never combine module controls into a
  shared panel or size all panels equally.
- Match the original module's Rack width in HP and preserve the Rack panel
  aspect ratio (15 px per HP by 380 px high at the reference scale).
- Use `RackModulePanel` and preserve original control positions; for knobs,
  keep the original center and standardize the diameter to 26 Rack units,
  scaled with the panel, so the knob-to-panel proportion is consistent.
- Assign knob cap colors by function through `BuchlaKnobRole`: frequency/tuning
  blue, level/amplitude orange, modulation red, envelope time yellow,
  harmonic shaping and balance white, and filter charcoal. Use the same role
  and color for the same function on every module.
- Preserve the original control order, placement, and control types. Keep
  controls such as waveform selectors that are available from the original
  module's context menu in an equivalent plugin context menu.
- When adding a module, update its DSP, parameter/state mapping, editor panel,
  parameter layout, and build sources together. Verify the complete build.
- Keep utility panels separate from Rack modules. The mixer maps Additator,
  FM-OP, and Sine to channels 1, 2, and 3, with a separate master fader.
