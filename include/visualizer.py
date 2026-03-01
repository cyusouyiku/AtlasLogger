import json
import os
import sys

def load_json(path):
    with open(path, 'r', encoding='utf-8') as f:
        return json.load(f)

def main():
    # Default path assumes run from repo root
    default_path = os.path.join('data', 'result.json')
    path = sys.argv[1] if len(sys.argv) > 1 else default_path
    if not os.path.exists(path):
        print(f"result file not found: {path}")
        sys.exit(1)

    data = load_json(path)
    total = data.get('total', 0)
    anomaly_count = data.get('anomaly_count', 0)
    anomalies = data.get('anomalies', [])
    print(f"Total entries: {total}")
    print(f"Anomalies: {anomaly_count}")
    print("Top 5 anomalies:")
    for e in anomalies[:5]:
        print(f" - {e.get('timestamp','')} {e.get('ip','')} {e.get('method','')} {e.get('url','')} status={e.get('status',0)} size={e.get('size',0)}")

    # Optional plotting
    try:
        import matplotlib.pyplot as plt
        # Simple bar showing anomaly vs normal
        normal = max(total - anomaly_count, 0)
        labels = ['Normal', 'Anomaly']
        values = [normal, anomaly_count]
        plt.bar(labels, values, color=['#4caf50', '#f44336'])
        plt.title('Anomaly Summary')
        plt.ylabel('Count')
        out_png = os.path.join('data', 'anomaly_summary.png')
        plt.savefig(out_png, bbox_inches='tight', dpi=150)
        print(f"Saved chart: {out_png}")
    except Exception as e:
        print(f"Plot skipped ({e}). Install matplotlib to enable charts: pip3 install matplotlib")

if __name__ == '__main__':
    main()


