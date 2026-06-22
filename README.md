# Circuit Simulator

Logica circuit simulator in C++17 met **5 design patterns** voor de HBO-ICT practica opdracht.

## Projectstructuur

```
circuit_simulator/
├── include/
│   ├── Node.h              # Abstract base class (Composite + Observer)
│   ├── Observer.h          # Observer interface (Observer pattern)
│   ├── NodeTypes.h         # InputHigh, InputLow, GateNode, ProbeNode
│   ├── LogicStrategy.h     # Strategy pattern: AND, OR, NOT, NAND, NOR, XOR
│   ├── NodeFactory.h       # Factory method: maakt nodes vanuit descriptor
│   ├── Circuit.h           # Adjacency list + simulatie
│   ├── Parser.h            # Leest input-file (Bijlage B formaat)
│   └── Simulator.h         # Facade: eenvoudige interface
├── src/
│   ├── main.cpp
│   └── Node.cpp            # notify() implementatie
├── .vscode/
│   ├── tasks.json
│   ├── launch.json
│   └── c_cpp_properties.json
├── full_adder.txt          # Voorbeeldinput
└── README.md
```

## De 5 Design Patterns

| Pattern | Klasse | Wat het doet |
|---------|--------|--------------|
| **Composite** | `Node` + subklassen | Boomstructuur van nodes met uniforme `evaluate()` interface |
| **Strategy** | `LogicStrategy` + implementaties | Poort-logica (AND, OR, XOR, etc) is inwisselbaar |
| **Factory Method** | `NodeFactory::create()` | Maakt juiste node-subklasse aan vanuit string descriptor |
| **Chain of Responsibility** | `Node::evaluate()` propagatie | Berekening loopt terug door de graaf tot alle inputs bekend zijn |
| **Observer** | `Observer` interface + `ProbeNode` | Probes observeren nodes en ontvangen notificatie bij waarde-verandering |

### 1. Composite Pattern
```
Node (abstract)
├── InputHighNode
├── InputLowNode
├── GateNode (bevat vector<Node>)
└── ProbeNode
```
Elk node-type deelt dezelfde `evaluate()` interface. Nodes kunnen inputs hebben die zelf weer nodes zijn → boom/graaf.

### 2. Strategy Pattern
```
GateNode bevat: LogicStrategy*
├── AndStrategy    : compute(inputs) → A & B
├── OrStrategy     : compute(inputs) → A | B
├── NotStrategy    : compute(inputs) → !A
├── XorStrategy    : compute(inputs) → A ^ B
├── NandStrategy   : compute(inputs) → !(A & B)
└── NorStrategy    : compute(inputs) → !(A | B)
```
Geen `if (type == "AND")` kettingen. Elk gate-type heeft zijn eigen strategy-klasse.

### 3. Factory Method Pattern
```cpp
// Parser roept aan:
auto node = NodeFactory::create("NODE1", "XOR");
// Factory bepaalt: XOR → maak GateNode met XorStrategy
```
Parser hoeft niets te weten over welke node-types bestaan.

### 4. Chain of Responsibility Pattern
```
simulate() roept evaluate() aan op ProbeNode
  ↓ ProbeNode vraagt zijn input om waarde
    ↓ GateNode vraagt zijn inputs om waarden
      ↓ GateNode vraagt zijn inputs om waarden
        ↓ InputHighNode geeft 1 terug
        ↓ InputLowNode geeft 0 terug
      ← GateNode berekent en geeft waarde terug
    ← GateNode berekent en geeft waarde terug
  ← ProbeNode print waarde
```
Berekening verspreidt zich automatisch door de keten van dependencies.

### 5. Observer Pattern
```
Circuit::buildConnections()
├── GateNode registreert zich als Observable
└── ProbeNode (Observer) registreert zich op GateNode
    ↓ ProbeNode::update() ontvangt notificatie
    ↓ Aanklepet: "Probe 'X' = 1"
```
Bij evaluate() roept elk node `notify()` aan op alle observers. ProbeNode leest waarden via de Observer callback.

## Bouwen en uitvoeren

### VS Code
1. Open de map `circuit_simulator/` in VS Code
2. Installeer de extensie **C/C++** (Microsoft)
3. Bouwen: `Ctrl+Shift+B`
4. Debuggen: `F5`

### Terminal
```bash
g++ -std=c++17 -Wall -I include src/main.cpp src/Node.cpp -o circuit_simulator
./circuit_simulator full_adder.txt
```

### Verwachte uitvoer (full-adder met A=1, B=0, Cin=1)
```
Logica simulator versie 0.14 build 1.

Output for all probe nodes:
Probe 'Sum' = 0
Probe 'Cout' = 1

...bye
```

## Input-file formaat (Bijlage B)

```
# Node sectie
A:      INPUT_HIGH;
B:      INPUT_LOW;
NODE1:  XOR;
Sum:    PROBE;

# Edge sectie
A:      NODE1;
B:      NODE1;
NODE1:  Sum;
```

Commentaar met `#`, whitespace wordt genegeerd.

## Beoordeling

Dit project demonstreert:
- **Objectmodel**: Composite pattern + inheritance
- **Datastructuur**: Adjacency list (map + vector)
- **Algoritme**: Chain of Responsibility propagatie door graph
- **Design patterns**: 5 klassieke patterns
- **Code kwaliteit**: Geen if-ketens voor poorten dankzij Strategy
