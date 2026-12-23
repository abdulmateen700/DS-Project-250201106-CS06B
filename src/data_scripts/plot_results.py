
import csv
from pathlib import Path
import matplotlib.pyplot as plt

# Project directories
ROOT = Path(__file__).resolve().parent.parent
CSV_FILE = ROOT / "src" / "benchmark_results.csv"
OUTPUT_DIR = ROOT / "benchmarks"

OUTPUT_DIR.mkdir(parents=True, exist_ok=True)

if not CSV_FILE.exists():
    raise FileNotFoundError(
        f"Benchmark file not found: {CSV_FILE}"
    )

# Read benchmark results
with open(CSV_FILE, "r", newline="") as file:
    reader = csv.DictReader(file)
    rows = list(reader)

if not rows:
    raise ValueError("Benchmark CSV contains no results.")

structures = [
    "Dynamic Array",
    "Singly Linked List",
    "Binary Search Tree"
]

operations = [
    ("Insertion_Average_us", "Insertion"),
    ("Search_Average_us", "Searching"),
    ("Update_Average_us", "Updating"),
    ("Deletion_Average_us", "Deletion")
]

dataset_sizes = sorted(
    set(int(row["DatasetSize"]) for row in rows)
)

# Generate one graph per operation
for column, operation in operations:

    plt.figure(figsize=(10, 6))

    for structure in structures:

        x_values = []
        y_values = []

        for size in dataset_sizes:

            matching = [
                row for row in rows
                if row["Structure"] == structure
                and int(row["DatasetSize"]) == size
            ]

            if matching:
                x_values.append(size)
                y_values.append(
                    float(matching[0][column])
                )

        if x_values:
            plt.plot(
                x_values,
                y_values,
                marker="o",
                label=structure
            )

    plt.title(f"{operation} Performance Comparison")
    plt.xlabel("Dataset Size (Number of Records)")
    plt.ylabel("Average Execution Time (Microseconds)")
    plt.legend()
    plt.grid(True)
    plt.tight_layout()

    output_file = (
        OUTPUT_DIR /
        f"{operation.lower()}_comparison.png"
    )

    plt.savefig(output_file, dpi=300)
    plt.close()

    print(f"Graph saved: {output_file}")

print("\nAll performance graphs generated successfully!")
