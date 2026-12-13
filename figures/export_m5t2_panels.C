void export_m5t2_panels() {
  gROOT->SetBatch(kTRUE);
  gStyle->SetOptStat(1110);
  gStyle->SetOptTitle(0);

  TFile *f = TFile::Open(
      "../TB2026_EM/TB2025/analysis/"
      "Result_DWCPSMC_DWCPSMCCC1CC2LCforEM/CalibDRC_Output/"
      "Run_15941_M5T2_PID_Calibration.root");
  if (!f || f->IsZombie()) {
    ::Error("export_m5t2_panels", "Cannot open ROOT file");
    return;
  }

  auto save2d = [&](const char *name, const char *outname, const char *xt,
                    const char *yt) {
    TH2D *h = (TH2D *)f->Get(name);
    if (!h) {
      ::Error("export_m5t2_panels", "Missing %s", name);
      return;
    }
    h = (TH2D *)h->Clone(Form("%s_clone", name));
    h->GetXaxis()->SetTitle(xt);
    h->GetYaxis()->SetTitle(yt);
    TCanvas c("c", "c", 700, 650);
    c.SetRightMargin(0.15);
    c.SetLeftMargin(0.14);
    c.SetBottomMargin(0.14);
    h->Draw("COLZ");
    c.SaveAs(Form("figures/%s.png", outname));
    c.SaveAs(Form("figures/%s.pdf", outname));
    ::Info("export_m5t2_panels", "saved %s", outname);
  };

  save2d("M5T2_DWC_X_corr2D_before", "dwc_x_corr2d_before", "DWC1 X (mm)",
         "DWC2 X (mm)");
  save2d("M5T2_DWC_Y_corr2D_before", "dwc_y_corr2d_before", "DWC1 Y (mm)",
         "DWC2 Y (mm)");
  save2d("M5T2_DWC_X_corr2D_after", "dwc_x_corr2d_after", "DWC1 X (mm)",
         "DWC2 X (mm)");
  save2d("M5T2_DWC_Y_corr2D_after", "dwc_y_corr2d_after", "DWC1 Y (mm)",
         "DWC2 Y (mm)");
  save2d("M5T2_DWC1_before", "dwc1_pos_before", "DWC1 X (mm)", "DWC1 Y (mm)");
  save2d("M5T2_DWC1_after", "dwc1_pos_after", "DWC1 X (mm)", "DWC1 Y (mm)");
  save2d("M5T2_DWC2_before", "dwc2_pos_before", "DWC2 X (mm)", "DWC2 Y (mm)");
  save2d("M5T2_DWC2_after", "dwc2_pos_after", "DWC2 X (mm)", "DWC2 Y (mm)");

  {
    TH1F *b = (TH1F *)f->Get("M5T2_PS_before");
    TH1F *d = (TH1F *)f->Get("M5T2_PS_after_DWC");
    TH1F *p = (TH1F *)f->Get("M5T2_PS_after");
    b->SetLineColor(kBlack);
    b->SetLineWidth(2);
    d->SetLineColor(kRed);
    d->SetLineWidth(2);
    p->SetLineColor(kGreen + 2);
    p->SetLineWidth(2);
    b->GetXaxis()->SetTitle("PS peakADC");
    b->GetYaxis()->SetTitle("Events");
    TCanvas c("cps", "cps", 800, 600);
    c.SetRightMargin(0.05);
    c.SetLeftMargin(0.14);
    c.SetBottomMargin(0.14);
    b->Draw("HIST");
    d->Draw("HIST SAME");
    p->Draw("HIST SAME");
    auto *leg = new TLegend(0.55, 0.65, 0.92, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->AddEntry(b, "Before PID", "l");
    leg->AddEntry(d, "After DWC", "l");
    leg->AddEntry(p, "After PS", "l");
    leg->Draw();
    auto *ln = new TLine(600, 0, 600, b->GetMaximum() * 0.9);
    ln->SetLineColor(kGreen + 2);
    ln->SetLineStyle(2);
    ln->SetLineWidth(2);
    ln->Draw();
    c.SaveAs("figures/ps_pid_m5t2.png");
    c.SaveAs("figures/ps_pid_m5t2.pdf");
  }

  {
    TH1F *b = (TH1F *)f->Get("M5T2_MC_before");
    TH1F *d = (TH1F *)f->Get("M5T2_MC_after_DWC");
    TH1F *p = (TH1F *)f->Get("M5T2_MC_after_PS");
    TH1F *a = (TH1F *)f->Get("M5T2_MC_after");
    b->SetLineColor(kBlack);
    b->SetLineWidth(2);
    d->SetLineColor(kRed);
    d->SetLineWidth(2);
    p->SetLineColor(kGreen + 2);
    p->SetLineWidth(2);
    a->SetLineColor(kMagenta);
    a->SetLineWidth(2);
    b->GetXaxis()->SetTitle("MC peakADC");
    b->GetYaxis()->SetTitle("Events");
    TCanvas c("cmc", "cmc", 800, 600);
    c.SetRightMargin(0.05);
    c.SetLeftMargin(0.14);
    c.SetBottomMargin(0.14);
    b->Draw("HIST");
    d->Draw("HIST SAME");
    p->Draw("HIST SAME");
    a->Draw("HIST SAME");
    auto *leg = new TLegend(0.55, 0.60, 0.92, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->AddEntry(b, "Before PID", "l");
    leg->AddEntry(d, "After DWC", "l");
    leg->AddEntry(p, "After PS", "l");
    leg->AddEntry(a, "After MC", "l");
    leg->Draw();
    auto *ln = new TLine(30, 0, 30, b->GetMaximum() * 0.9);
    ln->SetLineColor(kMagenta);
    ln->SetLineStyle(2);
    ln->SetLineWidth(2);
    ln->Draw();
    c.SaveAs("figures/mc_pid_m5t2.png");
    c.SaveAs("figures/mc_pid_m5t2.pdf");
  }

  ::Info("export_m5t2_panels", "done");
}
