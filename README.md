# ManyTEE

ManyTEE is a cross-MCU Trusted Execution Environment (TEE) abstraction layer
built on MMU-less virtualization. It extends the Bao-based CROSSCON Hypervisor
to host client software and Trusted OSes in isolated Software-Defined Execution
Environments (SDEEs), while preserving the TEE interfaces expected by existing
software.

> [!IMPORTANT]
> This repository contains a research prototype. It is not a production-ready
> TEE and should not be used as the sole protection mechanism for deployed
> systems.

## Goal

TEE software for microcontrollers is normally tied to the protection and
transition mechanisms of a particular architecture. TrustZone-M software, for
example, depends on the SAU/IDAU, Non-Secure Callable entry points and
Secure/Non-secure transitions. This coupling limits reuse on MCUs that expose
different isolation mechanisms. In addition, privileged Secure software can
access both Secure and Non-secure resources, so compromising a Trusted OS may
give an attacker authority over the rest of the system.

ManyTEE's goal is to **decouple Trusted OSes and their services from the MCU
architecture that hosts them**. It uses an external, privileged virtualization
layer to:

- enforce each environment's memory, peripheral and interrupt boundaries;
- host multiple independently isolated Trusted OS instances on one MCU;
- preserve client-to-service invocation, return and interrupt semantics;
- preserve standard client-facing interfaces and shared-memory communication;
- map the same TEE model onto heterogeneous MMU-less MCU architectures.

The Trusted OS remains trusted for the services it provides, but it does not
enforce the isolation boundary of other SDEEs.

## System architecture

<p align="center">
  <img src="imgs/manytee-system-architecture.png" width="850"
       alt="ManyTEE system architecture">
</p>

<p align="center"><em>
Figure 1 — ManyTEE architecture and an example SDEE configuration. The faded
RH850/U2A and AURIX TC4Dx columns are prospective ManyTEE ports.
</em></p>

ManyTEE divides the system into two SDEE roles:

- **client SDEEs (cSDEEs)** host bare-metal applications or an RTOS and its
  applications;
- **service-provider SDEEs (sSDEEs)** host a Trusted OS and its Trusted
  Applications (TAs).

SDEEs are connected in statically configured parent-child hierarchies. A client
may invoke only ancestor service providers in its own hierarchy. Private memory
remains inaccessible across SDEE boundaries, while explicitly configured
shared-memory channels carry service parameters and results.

At runtime, the Event Gateway receives calls, interrupts and aborts. The TEE
Semantics Handler coordinates service invocation and return, while the Generic
Event Handler processes conventional virtualization events. Platform-specific
core mechanisms implement SDEE stacking, scheduling, memory protection and
interrupt delivery.

## Implemented and evaluated platforms

The paper evaluates single-core configurations on the following targets:

| Target | Execution model | Isolation and interrupts |
| --- | --- | --- |
| NXP LPC55S69, Arm Cortex-M33 (Armv8-M) | ManyTEE in privileged Secure state; SDEEs in Non-secure state | SAU/MPU and NVIC |
| Renesas RZ/T2M, Arm Cortex-R52 (Armv8-R) | ManyTEE at EL2; SDEEs at EL1/EL0 | EL2/EL1 MPU and GIC |
| Digilent Genesys 2, 32-bit CVA6 (RISC-V) | ManyTEE in HS-mode; SDEEs in VS/VU-mode | SPMP and AIA (IMSIC + APLIC), with OpenSBI v1.3 |

The same FreeRTOS client and mTower TAs (HOTP, AES and BitcoinWallet) were
exercised through the GlobalPlatform interface on all three platforms. The
paper also evaluates two isolated mTower providers serving one client,
service-transition and interrupt latency, memory cost, and the confinement of
reported MCU TEE vulnerabilities.

## Setups in this repository

The configuration files define each SDEE hierarchy, image location, private
memory and MMIO regions, interrupts, and shared-memory channels. The following
setups correspond to the main experiments described in the paper:

| Purpose | Armv8-M / LPC55S69 | Armv8-R / RZ/T2M |
| --- | --- | --- |
| One mTower sSDEE with a FreeRTOS cSDEE | [`pervmtee-m`](configs/pervmtee-m/config.c) | [`pervmtee-r`](configs/pervmtee-r/config.c) |
| Two mTower sSDEEs in one client hierarchy | [`dual-pervmtee-m`](configs/dual-pervmtee-m/config.c) | [`dual-pervmtee-r`](configs/dual-pervmtee-r/config.c) |
| HOTP end-to-end macrobenchmark | [`pervmtee-m_marcobenchmark`](configs/pervmtee-m_marcobenchmark/config.c) | [`pervmtee-r_marcobenchmark`](configs/pervmtee-r_marcobenchmark/config.c) |
| SDEE context-switch benchmark | [`eval_three_bare_pervmtee-m_contextswitch`](configs/eval_three_bare_pervmtee-m_contextswitch/config.c) | [`eval_three_bare_pervmtee-r_contextswitch`](configs/eval_three_bare_pervmtee-r_contextswitch/config.c) |
| Interrupt-latency benchmark | [`eval_dual_pervmtee_intlat`](configs/eval_dual_pervmtee_intlat/config.c) | [`eval_pervmtee-rzt2m_intlat`](configs/eval_pervmtee-rzt2m_intlat/config.c) |

Additional bring-up configurations are available under [`configs/`](configs/).
The CVA6 platform backend is present under
[`src/platform/cva6-spmp/`](src/platform/cva6-spmp/), but this checkout does not
contain the RISC-V experiment configuration files used for the paper. The table
above therefore links only to setups that are available here.

## Building ManyTEE

The build requires GNU Make, a host GCC compiler and a suitable cross compiler.
Select both a platform and one of the configurations above. For example, with
an Arm GNU embedded toolchain available in `PATH`:

```sh
# Armv8-M: mTower + FreeRTOS
make PLATFORM=lpc55s69 \
     CONFIG=pervmtee-m \
     CROSS_COMPILE=arm-none-eabi-

# Armv8-R: mTower + FreeRTOS
make PLATFORM=rzt2m \
     CONFIG=pervmtee-r \
     CROSS_COMPILE=arm-none-eabi-
```

Build products are written to `bin/<platform>/<configuration>/`, including
`ManyTEE.elf`, `ManyTEE.bin`, a disassembly and an ELF metadata dump.
Use the corresponding `CONFIG` name to build another setup.

The configurations use `VM_IMAGE_LOADED(...)`: the mTower, FreeRTOS and
bare-metal guest images are built separately and must be loaded at the physical
addresses declared in the selected [`config.c`](configs/pervmtee-m/config.c).
Board initialization, image placement and flashing therefore depend on the
selected hardware setup and debugger/loader.

## Repository layout

- [`src/core/`](src/core/) — architecture-independent ManyTEE and hypervisor
  mechanisms;
- [`src/arch/`](src/arch/) — architecture-specific context, protection and
  interrupt support;
- [`src/platform/`](src/platform/) — board and SoC ports;
- [`src/sdees/`](src/sdees/) — SDEE handlers and TEE semantic adapters;
- [`configs/`](configs/) — SDEE hierarchies and experiment configurations;
- root-level `Test*.gdb` files — debugger scripts used during board experiments.

## Security scope and limitations

ManyTEE assumes that its privileged layer, platform firmware, boot-time
configuration and hardware enforcement are authentic and correct. It can block
or confine accesses outside a compromised SDEE's assigned resources, but it
does not repair vulnerabilities inside a Trusted OS or prevent an authorized
service from leaking its own secrets. Physical attacks, microarchitectural side
channels and denial-of-service attacks are outside the stated threat model. A
service provider that never returns can still block its dependent client,
although independently scheduled client hierarchies continue to run.

## Paper

This implementation is described in **“ManyTEE: Decoupling Trusted Execution
Environments from Microcontroller Architectures.”** Please use the publication's
final bibliographic metadata when citing the work.

## Origins, license and acknowledgement

ManyTEE is built on Bao v2.0.0 and the
[CROSSCON Hypervisor](https://github.com/crosscon/CROSSCON-Hypervisor). See
[`LICENSE`](LICENSE) for licensing information.

This work was developed as part of the
[CROSSCON project](https://crosscon.eu/), funded by the European Union's Horizon
Europe research and innovation programme under grant agreement No. 101070537.
