# WifiCoin

WifiCoin is an open-source **coin-operated WiFi hotspot system** built with **ESP32** and designed for future **MikroTik Hotspot** integration.

The project aims to provide a simple self-service internet access solution where users insert coins to receive internet access automatically.

---

## Features

- Coin-based internet access
- ESP32 integration
- Real-time communication using WebSocket
- User session management
- Transaction history
- Usage statistics
- Monitoring dashboard *(in development)*
- Modular and extensible architecture

---

## Project Goals

- Build a reliable coin-operated hotspot system.
- Keep the business logic independent from hardware.
- Provide a clean and maintainable architecture.
- Support future integration with MikroTik.
- Document every development stage.

---

## Project Structure

```text
WifiCoin/
│
├── docs/          # Project documentation
├── esp32/         # ESP32 firmware
├── js/            # Application logic
├── css/           # Stylesheets
├── assets/        # Images and static assets
├── index.html
└── README.md
```

---

## Documentation

Project documentation is available in the **docs/** directory.

It contains design decisions, architecture, implementation notes, and development progress.

---

## Development Status

🚧 **Active Development**

WifiCoin is currently under active development, with new features being implemented incrementally while maintaining a stable architecture and comprehensive documentation.

---

## Contributing

Contributions, suggestions, and feedback are welcome.

If you would like to contribute, feel free to open an issue or submit a pull request.

---

## Development Documentation

<p align="center">
  <a href="https://hackmd.io/@maidiridani/rkVg1rqVzg/edit">
    <img src="assets/hackmd-logo-kotak.png" alt="HackMD" height="42">
  </a>
  <br>
  <strong>Step-by-Step Development Documentation</strong>
  <br>
  <a href="https://hackmd.io/@maidiridani/rkVg1rqVzg/edit">
    View and Update Project Documentation
  </a>
</p>

### Step-by-Step Development Log

All contributors **must maintain clear, structured, and consistent development documentation** in the HackMD document.

The documentation is not only a development log but also a record of how the WifiCoin architecture evolves over time. Every episode should make it easy for future contributors to understand **what was built, why it was built, and how it affects the overall system**.

### Documentation Rules

- Document every development **episode** separately.
- Keep the documentation synchronized with the latest implementation.
- Explain the purpose, implementation, important technical decisions, and testing results.
- Preserve previous documentation; update it only when necessary.
- Follow the same structure for every episode to keep the documentation consistent.

### Standard Episode Structure

Each episode should follow this structure:

```text
# WifiCoin Episode X -by(yourname)

## Tujuan
## Gambaran
## Tujuan Akhir
## Ruang Lingkup Episode X
## Definisi Selesai (Definition of Done)

Status

## Ringkasan Episode

## Step by Step
### Main Section
#### Detailed Implementation

## Hasil Pengujian

## Arsitektur Akhir Episode

## Dampak terhadap Arsitektur

## Catatan Arsitektur

## Kesiapan untuk Episode Berikutnya

## Pelajaran dari Episode Ini

## Posisi Episode dalam Roadmap
```

### Heading Convention

To keep the documentation clean and consistent:

- Use **only one H1 (`#`)** for the episode title.
- Use **H2 (`##`)** for all major sections.
- Use **H3 (`###`)** for subsections.
- Use **H4 (`####`)** only when additional detail is necessary.
- Do **not** skip heading levels (for example, `##` directly to `####`).

### Documentation Principles

Every episode should answer these questions:

- **What** was implemented?
- **Why** was it needed?
- **How** was it implemented?
- **What changed** compared to the previous episode?
- **How was it tested?**
- **How does it prepare the next episode?**

### Technical Documentation Guidelines

- Explain architectural decisions, not only source code changes.
- Include diagrams whenever they help explain the system.
- Keep implementation details accurate and synchronized with the source code.
- Do not remove previous architectural history unless it is intentionally replaced.
- If an architectural decision is postponed, record it as a note or technical debt instead of silently removing it.

This documentation serves as the project's engineering journal and should accurately reflect the evolution of WifiCoin from the first prototype to the final production system.

### Documentation Ownership

Every contributor is responsible for documenting the changes introduced in the episode they worked on.

When modifying an existing episode:

- Preserve the original documentation whenever possible.
- Do not remove technical explanations written by previous contributors without discussion.
- New observations, architectural notes, or recommendations should be added as new sections instead of replacing existing documentation.


---
### Confidentiality Notice

> [!WARNING]
> This repository and its associated development documentation are **private** and intended exclusively for authorized project contributors.
>
> All project materials including the HackMD documentation, architecture notes, implementation details, discussions, and any other internal resources are considered **confidential**.
>
> **Do not share, copy, redistribute, publish, or grant access to any project materials to anyone outside this project without explicit permission from the project owner.**
>
> By contributing to WifiCoin, you agree to respect the confidentiality of all internal project information and use it solely for the purpose of contributing to this project.
