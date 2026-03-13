import numpy as np
import matplotlib.pyplot as plt
from matplotlib.colors import LinearSegmentedColormap
from mpl_toolkits.mplot3d import Axes3D
import os

# --- Physics Constants ---
C_S = 5200.0  # Speed of sound in tungsten (m/s)

def load_geant4_hits(particle_type):
    filename = f"hits_{particle_type}.csv"
    if not os.path.exists(filename):
        print(f"Error: {filename} not found.")
        return None
    data = np.genfromtxt(filename, delimiter=',', skip_header=1)
    return data

def load_geant4_summary(particle_type):
    filename = f"summary_{particle_type}.csv"
    if not os.path.exists(filename):
        print(f"Error: {filename} not found.")
        return None
    data = np.genfromtxt(filename, delimiter=',', skip_header=1)
    return data

def simulate_acoustic_waveform(radial_rms_mm, pressure_pa):
    r_eff_m = radial_rms_mm * 1e-3 * 1.55 # RMS to RM equivalent
    f_peak = C_S / (2 * np.pi * r_eff_m)
    t = np.linspace(0, 150e-6, 1024)
    dt = t[1] - t[0]
    sigma_t = r_eff_m / C_S
    t0 = 50e-6
    pulse = -(t - t0) / sigma_t * np.exp(-((t - t0)**2) / (2 * sigma_t**2))
    waveform = pulse * pressure_pa
    fft_vals = np.abs(np.fft.rfft(waveform))
    freqs = np.fft.rfftfreq(len(t), d=dt)
    return t * 1e6, waveform, freqs / 1e3, fft_vals, f_peak / 1000.0

def generate_combined_report():
    # Use a clean light theme
    plt.style.use('seaborn-v0_8-whitegrid')
    
    hits_e = load_geant4_hits('e-')
    sum_e = load_geant4_summary('e-')
    hits_p = load_geant4_hits('e+')
    sum_p = load_geant4_summary('e+')
    
    if any(v is None for v in [hits_e, sum_e, hits_p, sum_p]):
        print("Missing required CSV data files.")
        return

    fig = plt.figure(figsize=(20, 12))
    fig.patch.set_facecolor('#ffffff')
    
    main_title = "Thermoacoustic Analysis: Electron vs Positron Beam"
    fig.suptitle(main_title, fontsize=28, fontweight='bold', color='#1a1a1a', y=0.97)

    # Panel colors
    color_e = '#1f77b4' # Muted blue
    color_p = '#d62728' # Muted red

    # 1. 3D Hits Comparison (Sub-grids or split)
    ax1 = fig.add_subplot(2, 2, 1, projection='3d')
    # Sampling for visualization
    def get_sample(data):
        return data[np.random.choice(len(data), 2000, replace=False)] if len(data) > 2000 else data
    
    sample_e = get_sample(hits_e)
    sample_p = get_sample(hits_p)
    
    # We'll plot them with slight offsets or different markers
    ax1.scatter(sample_e[:, 1], sample_e[:, 2], sample_e[:, 3], c=color_e, s=2, alpha=0.3, label='Electrons')
    ax1.scatter(sample_p[:, 1] + 20, sample_p[:, 2], sample_p[:, 3], c=color_p, s=2, alpha=0.3, label='Positrons (offset)')
    
    ax1.set_title("3D Energy Deposition (Geant4 Monte Carlo)", fontsize=18, pad=15)
    ax1.set_zlim(-80, 80)
    ax1.view_init(elev=25, azim=35)
    ax1.set_xlabel("X (mm)")
    ax1.set_ylabel("Y (mm)")
    ax1.set_zlabel("Z (mm)")
    ax1.legend(loc='upper right', frameon=True)

    # 2. Reconstructed Acoustic Waveforms
    ax2 = fig.add_subplot(2, 2, 2)
    ms_e, mp_e = np.mean(sum_e[:, 5]), np.mean(sum_e[:, 6])
    ms_p, mp_p = np.mean(sum_p[:, 5]), np.mean(sum_p[:, 6])
    
    t_e, w_e, _, _, _ = simulate_acoustic_waveform(ms_e, mp_e)
    t_p, w_p, _, _, _ = simulate_acoustic_waveform(ms_p, mp_p)
    
    ax2.plot(t_e, w_e, color=color_e, lw=3, label='Electron Pulse')
    ax2.plot(t_p, w_p, color=color_p, lw=3, label='Positron Pulse', alpha=0.8)
    ax2.fill_between(t_e, w_e, alpha=0.1, color=color_e)
    ax2.fill_between(t_p, w_p, alpha=0.1, color=color_p)
    
    ax2.set_title("Time-Domain Acoustic Signatures", fontsize=18)
    ax2.set_xlabel("Time (µs)")
    ax2.set_ylabel("Pressure (Pa)")
    ax2.set_xlim(35, 75)
    ax2.legend(fontsize=12)

    # 3. Frequency Spectrum Comparison (The "Show-off" Plot)
    ax3 = fig.add_subplot(2, 2, 3)
    _, _, f_e, spec_e, fp_e = simulate_acoustic_waveform(ms_e, 1.0)
    _, _, f_p, spec_p, fp_p = simulate_acoustic_waveform(ms_p, 1.0)
    
    ax3.plot(f_e, spec_e / np.max(spec_e), color=color_e, lw=4, label=f'e- Peak: {fp_e:.1f} kHz')
    ax3.plot(f_p, spec_p / np.max(spec_p), color=color_p, lw=4, label=f'e+ Peak: {fp_p:.1f} kHz', alpha=0.8)
    
    # Highlight the shift
    ax3.axvspan(fp_p, fp_e, color='yellow', alpha=0.2, label=f"Spectral Shift: {fp_e - fp_p:.1f} kHz")
    ax3.annotate('', xy=(fp_e, 0.8), xytext=(fp_p, 0.8), 
                 arrowprops=dict(arrowstyle='<->', color='black', lw=2))
    
    ax3.set_title("Acoustic Frequency Signature Comparison", fontsize=18)
    ax3.set_xlabel("Frequency (kHz)")
    ax3.set_ylabel("Normalized Amplitude")
    ax3.set_xlim(0, 180)
    ax3.legend(fontsize=12, loc='upper right')

    # 4. Energy Profile & Widening Highlight
    ax4 = fig.add_subplot(2, 2, 4)
    # Histogram of radial widths
    ax4.hist(sum_e[:, 5], bins=15, color=color_e, alpha=0.5, label='Electron RMS', density=True)
    ax4.hist(sum_p[:, 5], bins=15, color=color_p, alpha=0.5, label='Positron RMS', density=True)
    
    ax4.axvline(ms_e, color=color_e, ls='--', lw=2)
    ax4.axvline(ms_p, color=color_p, ls='--', lw=2)
    
    ax4.set_title("Shower Width Distribution (RMS)", fontsize=18)
    ax4.set_xlabel("Radial RMS (mm)")
    ax4.set_ylabel("Probability")
    ax4.set_xlim(ms_e - 1.5, ms_p + 1.5)
    
    # Textual summary in the corner
    summary_text = (f"Electron RM: {ms_e*1.55:.2f} mm\n"
                    f"Positron RM: {ms_p*1.55:.2f} mm\n"
                    f"Frequency Delta: {fp_e - fp_p:.1f} kHz")
    ax4.text(0.65, 0.75, summary_text, transform=ax4.transAxes, fontsize=12,
             verticalalignment='top', bbox=dict(boxstyle='round,pad=0.5', facecolor='white', alpha=0.8))
    ax4.legend(fontsize=12)

    plt.tight_layout(rect=[0, 0.03, 1, 0.95])
    
    output_name = "geant4_comparison.png"
    plt.savefig(output_name, dpi=150)
    print(f"Consolidated light-mode report saved as {output_name}")

if __name__ == "__main__":
    generate_combined_report()
