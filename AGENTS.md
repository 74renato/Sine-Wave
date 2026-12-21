# VCV Rack module integration rules

- Give every VCV Rack module its own panel; never combine module controls into a
  shared panel or size all panels equally.
- Match the original module's Rack width in HP and preserve the Rack panel
  aspect ratio (15 px per HP by 380 px high at the reference scale).
- Use `RackModulePanel`; preserve original control centers, order, types, and
  labels. Every knob and button keeps the size of the original VCV widget,
  read from the upstream ModuleWidget and scaled with the panel.
- Keep the controls symmetrically spaced relative to the printed frame where
  the original layout allows it; preserve asymmetric positions that are part of
  the original module design.
- Assign knob cap colors by function through `BuchlaKnobRole`: frequency/tuning
  blue, level/amplitude orange, modulation red, envelope time yellow,
  harmonic shaping and balance white, and filter charcoal. Use the same role
  and color for the same function on every module.
- Add every original module parameter and control mapping as part of the same
  module integration. Keep context-menu selectors in an equivalent plugin menu.
- Integrate module DSP and behavior from the official upstream source repository,
  pinned to a release or commit. Keep upstream source files unchanged; put all
  JUCE/VCV compatibility code in the wrapper. Do not recreate, approximate, or
  simplify a module's DSP, parameters, state, or context-menu behavior. Verify
  imported source against the pinned upstream revision. If its required runtime
  or dependencies are unavailable, report the blocker instead of substituting
  custom behavior.
- Place new vertical Rack modules after the last module in the current row;
  wrap later modules to another row when the available width is filled.
- When adding a module, update its DSP, parameter/state mapping, editor panel,
  parameter layout, and build sources together. Verify the complete build.
- Keep utility panels separate from Rack modules. The mixer maps Additator,
  FM-OP, and Sine to channels 1, 2, and 3, with a separate master fader.
