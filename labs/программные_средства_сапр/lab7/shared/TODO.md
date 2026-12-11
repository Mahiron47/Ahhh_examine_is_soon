# 3D Engine

- [ ] class `Parser` with path to source folder
- [ ] interface `IRenderable`
  - [ ] func `virtual draw -> void` 
- [ ] interface `IMovable`
  - [ ] func `virtual move -> void` 
- [ ] interface `IScalable`
  - [ ] func `virtual scale -> void` 
- [ ] interface `IRotatable` 
  - [ ] func `virtual rotate -> void` 
- [ ] class `Mesh` with vertexes, vertexes connections and polygons by vertexes trace
  - [ ] inherit `IRederable`, `IMovable`, `IScalable`, `IRotatable`
  - [ ] release heat display mechanism by functor `(*)() -> void`
    - [ ] every vertex data must contain heat param
- [ ] class `Grid` with dots factor
  - [ ] inherit `IRederable`, `IMovable`, `IScalable`

----