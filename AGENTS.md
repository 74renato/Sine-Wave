# VCV Rack module integration rules

- Give every VCV Rack module its own panel; never combine module controls into a
  shared panel or size all panels equally.
- Match the original module's Rack width in HP and preserve the Rack panel
  aspect ratio (15 px per HP by 380 px high at the reference scale).
- Use `RackModulePanel` and the original widget coordinates and control sizes
  for all panel controls. Coordinates are the original Rack widget's top-left
  positions.
- Preserve the original control order, placement, and control types. Keep
  controls such as waveform selectors that are available from the original
  module's context menu in an equivalent plugin context menu.
- When adding a module, update its DSP, parameter/state mapping, editor panel,
  parameter layout, and build sources together. Verify the complete build.
