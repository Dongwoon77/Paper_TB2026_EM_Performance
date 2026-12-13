// Match Hadronic DWC correlation plot style (chapter3/DWC_x_corr_*.png)
void export_dwc_corr_styled() {
  gROOT->SetBatch(kTRUE);
  gStyle->SetOptStat(0);
  gStyle->SetOptTitle(0);
  gStyle->SetPalette(55);  // RainBow

  TFile *f = TFile::Open(
      "../TB2026_EM/TB2025/analysis/"
      "Result_DWCPSMC_DWCPSMCCC1CC2LCforEM/CalibDRC_Output/"
      "Run_15941_M5T2_PID_Calibration.root");
  if (!f || f->IsZombie()) {
    ::Error("export_dwc_corr_styled", "Cannot open ROOT file");
    return;
  }

  auto to_wide = [](TH2D *src, const char *name) -> TH2D * {
    auto *h = new TH2D(name, "", 480, -120., 120., 480, -120., 120.);
    h->SetDirectory(nullptr);
    for (int ix = 1; ix <= src->GetNbinsX(); ++ix) {
      for (int iy = 1; iy <= src->GetNbinsY(); ++iy) {
        const double c = src->GetBinContent(ix, iy);
        if (c == 0)
          continue;
        const int bx =
            h->GetXaxis()->FindBin(src->GetXaxis()->GetBinCenter(ix));
        const int by =
            h->GetYaxis()->FindBin(src->GetYaxis()->GetBinCenter(iy));
        h->SetBinContent(bx, by, h->GetBinContent(bx, by) + c);
      }
    }
    h->SetEntries(src->GetEntries());
    return h;
  };

  auto draw_one = [&](const char *hname, const char *outname, const char *xt,
                      const char *yt, const char *step) {
    TH2D *href = (TH2D *)f->Get(hname);
    if (!href) {
      ::Error("export_dwc_corr_styled", "Missing %s", hname);
      return;
    }
    TH2D *h = to_wide(href, Form("%s_wide", outname));
    h->GetXaxis()->SetTitle(xt);
    h->GetYaxis()->SetTitle(yt);
    h->GetZaxis()->SetTitle("events");
    h->GetXaxis()->CenterTitle(false);
    h->GetYaxis()->CenterTitle(false);
    h->GetZaxis()->CenterTitle(true);
    h->GetXaxis()->SetTitleSize(0.05);
    h->GetYaxis()->SetTitleSize(0.05);
    h->GetZaxis()->SetTitleSize(0.05);
    h->GetXaxis()->SetLabelSize(0.045);
    h->GetYaxis()->SetLabelSize(0.045);
    h->GetZaxis()->SetLabelSize(0.040);
    h->GetXaxis()->SetTitleOffset(1.1);
    h->GetYaxis()->SetTitleOffset(1.3);
    h->GetZaxis()->SetTitleOffset(0.9);
    h->SetMinimum(0);

    TCanvas c("c", "c", 800, 700);
    c.SetLeftMargin(0.13);
    c.SetRightMargin(0.15);
    c.SetBottomMargin(0.13);
    c.SetTopMargin(0.08);
    h->Draw("COLZ");

    TLatex latex;
    latex.SetNDC();
    latex.SetTextFont(62);
    latex.SetTextSize(0.045);
    latex.SetTextAlign(11);
    latex.DrawLatex(0.13, 0.935, "TB2026");
    latex.SetTextAlign(31);
    latex.SetTextFont(42);
    latex.DrawLatex(0.85, 0.935, "e^{+} beam (40 GeV)");

    // Step label inside frame (top-left)
    latex.SetTextAlign(11);
    latex.SetTextFont(42);
    latex.SetTextSize(0.035);
    latex.DrawLatex(0.155, 0.875, step);

    // Borderless stats (top-right inside frame)
    latex.SetTextSize(0.032);
    const double sx = 0.58;
    double sy = 0.875;
    const double dy = 0.038;
    latex.DrawLatex(sx, sy, Form("Entries: %d", (int)h->GetEntries()));
    sy -= dy;
    latex.DrawLatex(sx, sy, Form("Mean x: %.2f", h->GetMean(1)));
    sy -= dy;
    latex.DrawLatex(sx, sy, Form("Mean y: %.2f", h->GetMean(2)));
    sy -= dy;
    latex.DrawLatex(sx, sy, Form("Std Dev x: %.2f", h->GetStdDev(1)));
    sy -= dy;
    latex.DrawLatex(sx, sy, Form("Std Dev y: %.2f", h->GetStdDev(2)));

    c.SaveAs(Form("figures/%s.png", outname));
    c.SaveAs(Form("figures/%s.pdf", outname));
    ::Info("export_dwc_corr_styled", "saved %s (entries=%g)", outname,
           h->GetEntries());
    delete h;
  };

  draw_one("M5T2_DWC_X_corr2D_before", "dwc_x_corr2d_before", "DWC1 X [mm]",
           "DWC2 X [mm]", "Step 0: No cuts");
  draw_one("M5T2_DWC_Y_corr2D_before", "dwc_y_corr2d_before", "DWC1 Y [mm]",
           "DWC2 Y [mm]", "Step 0: No cuts");
  draw_one("M5T2_DWC_X_corr2D_after", "dwc_x_corr2d_after", "DWC1 X [mm]",
           "DWC2 X [mm]", "Step 1: DWC correlation cut");
  draw_one("M5T2_DWC_Y_corr2D_after", "dwc_y_corr2d_after", "DWC1 Y [mm]",
           "DWC2 Y [mm]", "Step 1: DWC correlation cut");
}
