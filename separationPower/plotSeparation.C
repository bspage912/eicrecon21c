
int plotSeparation()
{
  gStyle->SetOptStat(0);

  double momenta[10] = {4.0, 5.0, 6.0, 7.0, 7.5, 8.0, 8.5, 9.0, 9.5, 10.0};
  double momentaE[5] = {1.5, 2.0, 2.5, 3.0, 3.5};
  
  double pionCA_1620[10] = {276.25, 277.06, 277.46, 277.62, 277.76, 277.75, 277.86, 277.79, 277.97, 277.99};
  double kaonCA_1620[10] = {250.47, 260.94, 266.33, 269.70, 270.91, 271.83, 272.54, 273.23, 273.76, 274.31};

  double pionCA_2025[10] = {276.32, 277.01, 277.37, 277.66, 277.71, 277.84, 277.80, 277.94, 277.87, 277.94};
  double kaonCA_2025[10] = {250.66, 260.95, 266.23, 269.57, 270.78, 271.59, 272.43, 272.96, 273.77, 274.08};

  double pionCA_2530[10] = {276.01, 276.80, 277.27, 277.34, 277.61, 277.57, 277.50, 277.68, 277.53, 277.66};
  double kaonCA_2530[10] = {250.45, 260.70, 266.13, 269.43, 270.55, 271.44, 272.36, 272.94, 273.51, 273.95};

  double pionCA_3035[10] = {276.22, 276.93, 277.26, 277.46, 277.56, 277.48, 277.60, 277.56, 277.63, 277.67};
  double kaonCA_3035[10] = {250.34, 260.81, 266.30, 269.52, 270.73, 271.61, 272.40, 273.14, 273.67, 274.10};

  double pionECA_1620[5] = {263.08, 270.04, 273.12, 274.62, 275.69};
  double elecECA_1620[5] = {278.42, 278.26, 278.33, 278.32, 278.22};

  double pionECA_2025[5] = {262.94, 269.79, 272.88, 274.66, 275.66};
  double elecECA_2025[5] = {278.32, 278.30, 278.34, 278.34, 278.37};

  double pionECA_2530[5] = {262.72, 269.63, 272.73, 274.36, 275.51};
  double elecECA_2530[5] = {278.13, 278.12, 278.08, 278.13, 278.13};

  double pionECA_3035[5] = {262.85, 269.85, 273.00, 274.61, 275.67};
  double elecECA_3035[5] = {278.32, 278.39, 278.13, 278.21, 278.22};
  
  double pionSigma_1620[10] = {2.02, 1.92, 1.99, 2.02, 2.07, 2.01, 1.98, 1.97, 1.95, 1.94};
  double kaonSigma_1620[10] = {2.20, 2.10, 2.05, 2.02, 2.08, 2.01, 2.06, 2.01, 2.11, 2.10};

  double pionSigma_2025[10] = {1.70, 1.71, 1.74, 1.84, 1.78, 1.81, 1.79, 1.74, 1.78, 1.76};
  double kaonSigma_2025[10] = {1.87, 1.84, 1.80, 1.83, 1.80, 1.73, 1.83, 1.80, 1.82, 1.76};

  double pionSigma_2530[10] = {1.79, 1.86, 1.80, 1.87, 1.84, 1.83, 1.85, 1.85, 1.83, 1.77};
  double kaonSigma_2530[10] = {2.03, 1.88, 1.89, 1.93, 1.91, 1.88, 1.96, 1.86, 1.87, 1.82};

  double pionSigma_3035[10] = {2.31, 2.31, 2.17, 2.39, 2.33, 2.27, 2.29, 2.21, 2.24, 2.25};
  double kaonSigma_3035[10] = {2.89, 2.67, 2.58, 2.45, 2.33, 2.46, 2.37, 2.33, 2.31, 2.25};

  double pionESigma_1620[5] = {2.13, 2.06, 2.04, 2.02, 2.09};
  double elecESigma_1620[5] = {2.12, 2.17, 1.97, 2.04, 1.98};

  double pionESigma_2025[5] = {1.85, 1.83, 1.78, 1.75, 1.83};
  double elecESigma_2025[5] = {1.85, 1.90, 1.81, 1.77, 1.76};

  double pionESigma_2530[5] = {1.97, 2.04, 2.01, 1.93, 1.83};
  double elecESigma_2530[5] = {1.94, 1.94, 1.93, 1.92, 1.92};

  double pionESigma_3035[5] = {2.78, 2.46, 2.41, 2.26, 2.37};
  double elecESigma_3035[5] = {2.44, 2.44, 2.35, 2.26, 2.33};

  double pionKaonSigma_1620[10] = {0.0};
  double pionKaonSigma_2025[10] = {0.0};
  double pionKaonSigma_2530[10] = {0.0};
  double pionKaonSigma_3035[10] = {0.0};

  double pionElecSigma_1620[5] = {0.0};
  double pionElecSigma_2025[5] = {0.0};
  double pionElecSigma_2530[5] = {0.0};
  double pionElecSigma_3035[5] = {0.0};


  // Calculate Sigma Separation = pion-kaon/(0.5*(sigpi - sigka))
  for(int i=0; i<10; i++)
    {
      double sigma1620 = std::abs(pionCA_1620[i]-kaonCA_1620[i])/(0.5*(pionSigma_1620[i]+kaonSigma_1620[i]));
      pionKaonSigma_1620[i] = sigma1620;

      double sigma2025 = std::abs(pionCA_2025[i]-kaonCA_2025[i])/(0.5*(pionSigma_2025[i]+kaonSigma_2025[i]));
      pionKaonSigma_2025[i] = sigma2025;

      double sigma2530 = std::abs(pionCA_2530[i]-kaonCA_2530[i])/(0.5*(pionSigma_2530[i]+kaonSigma_2530[i]));
      pionKaonSigma_2530[i] = sigma2530;

      double sigma3035 = std::abs(pionCA_3035[i]-kaonCA_3035[i])/(0.5*(pionSigma_3035[i]+kaonSigma_3035[i]));
      pionKaonSigma_3035[i] = sigma3035;
    }

  for(int i=0; i<5; i++)
    {
      double sigma1620 = std::abs(pionECA_1620[i]-elecECA_1620[i])/(0.5*(pionESigma_1620[i]+elecESigma_1620[i]));
      pionElecSigma_1620[i] = sigma1620;

      double sigma2025 = std::abs(pionECA_2025[i]-elecECA_2025[i])/(0.5*(pionESigma_2025[i]+elecESigma_2025[i]));
      pionElecSigma_2025[i] = sigma2025;

      double sigma2530 = std::abs(pionECA_2530[i]-elecECA_2530[i])/(0.5*(pionESigma_2530[i]+elecESigma_2530[i]));
      pionElecSigma_2530[i] = sigma2530;

      double sigma3035 = std::abs(pionECA_3035[i]-elecECA_3035[i])/(0.5*(pionESigma_3035[i]+elecESigma_3035[i]));
      pionElecSigma_3035[i] = sigma3035;
    }


  // Make Graphs
  TGraph *grSigmaPiK1620 = new TGraph(10,momenta,pionKaonSigma_1620);
  TGraph *grSigmaPiK2025 = new TGraph(10,momenta,pionKaonSigma_2025);
  TGraph *grSigmaPiK2530 = new TGraph(10,momenta,pionKaonSigma_2530);
  TGraph *grSigmaPiK3035 = new TGraph(10,momenta,pionKaonSigma_3035);

  TGraph *grSigmaPiE1620 = new TGraph(5,momentaE,pionElecSigma_1620);
  TGraph *grSigmaPiE2025 = new TGraph(5,momentaE,pionElecSigma_2025);
  TGraph *grSigmaPiE2530 = new TGraph(5,momentaE,pionElecSigma_2530);
  TGraph *grSigmaPiE3035 = new TGraph(5,momentaE,pionElecSigma_3035);


  // Plot
  TCanvas *c1 = new TCanvas("c1","Pi-K Separation",800,600);
  c1->Clear();
  c1->Divide(1,1);
  c1->cd(1);

  TH2D *hPiK = new TH2D("hPiK",";Particle Momentum [GeV/c];#pi-k Separation Power (#sigma)",1,3.5,10.5,1,0.0,16.0);
  hPiK->Draw();

  grSigmaPiK1620->Draw("*");
  grSigmaPiK1620->SetMarkerStyle(20);
  grSigmaPiK1620->SetMarkerColor(kBlue);

  grSigmaPiK2025->Draw("*");
  grSigmaPiK2025->SetMarkerStyle(21);
  grSigmaPiK2025->SetMarkerColor(kRed);

  grSigmaPiK2530->Draw("*");
  grSigmaPiK2530->SetMarkerStyle(33);
  grSigmaPiK2530->SetMarkerColor(kGreen+2);

  grSigmaPiK3035->Draw("*");
  grSigmaPiK3035->SetMarkerStyle(34);
  grSigmaPiK3035->SetMarkerColor(kAzure+8);

  TF1 *f1 = new TF1("f1","0.0*x+3.0",3.5,10.5);
  f1->SetLineColor(kOrange);
  f1->Draw("SAME");

  TLegend *leg1 = new TLegend(0.50,0.88,0.88,0.65);
  leg1->SetBorderSize(1);
  leg1->AddEntry(grSigmaPiK1620,"-2.0 < #eta < -1.6","p");
  leg1->AddEntry(grSigmaPiK2025,"-2.5 < #eta < -2.0","p");
  leg1->AddEntry(grSigmaPiK2530,"-3.0 < #eta < -2.5","p");
  leg1->AddEntry(grSigmaPiK3035,"-3.5 < #eta < -3.0","p");
  leg1->Draw();


  TCanvas *c2 = new TCanvas("c2","Pi-e Separation",800,600);
  c2->Clear();
  c2->Divide(1,1);
  c2->cd(1);

  TH2D *hPiE = new TH2D("hPiE",";Particle Momentum [GeV/c];#pi-e Separation Power (#sigma)",1,1.0,4.0,1,0.0,10.0);
  hPiE->Draw();

  grSigmaPiE1620->Draw("*");
  grSigmaPiE1620->SetMarkerStyle(20);
  grSigmaPiE1620->SetMarkerColor(kBlue);

  grSigmaPiE2025->Draw("*");
  grSigmaPiE2025->SetMarkerStyle(21);
  grSigmaPiE2025->SetMarkerColor(kRed);

  grSigmaPiE2530->Draw("*");
  grSigmaPiE2530->SetMarkerStyle(33);
  grSigmaPiE2530->SetMarkerColor(kGreen+2);

  grSigmaPiE3035->Draw("*");
  grSigmaPiE3035->SetMarkerStyle(34);
  grSigmaPiE3035->SetMarkerColor(kAzure+8);

  TF1 *f2 = new TF1("f2","0.0*x+3.0",1.0,4.0);
  f2->SetLineColor(kOrange);
  f2->Draw("SAME");

  return 0;
}
