TFile *f[10];

TCanvas *c[30];

int energyFlag;

void plotSim(int flag = 0)
{
  //gStyle->SetOptStat(0);

  energyFlag = flag;
  if(energyFlag == 0)
    cout << "Looking at 10x100 Beam Energy" << endl;
  if(energyFlag == 1)
    cout << "Looking at 10x275 Beam Energy" << endl;

  // Files
  TString rootHistFnameA;
  TString rootHistFnameB;
  TString rootHistFnameC;
  TString rootHistFnameD;
  TString rootHistFnameE;
  TString rootHistFnameF;
  TString rootHistFnameG;
  TString rootHistFnameH;
  TString rootHistFnameI;

  if(energyFlag == 0)
    {
      rootHistFnameA="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simCoulomb_full_100K.hist.root";
      rootHistFnameB="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simEbg_full_100K.hist.root";
      rootHistFnameC="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simPbg_full_100K.hist.root";
      rootHistFnameD="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simSynrad_full_800K.hist.root";
      rootHistFnameE="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simTouschek_full_100K.hist.root";
      rootHistFnameF="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simDIS_lowQ2_full_100K.hist.root";
      rootHistFnameG="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simDIS_1to10_full_100K.hist.root";
      rootHistFnameH="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simDIS_10to100_full_100K.hist.root";
      rootHistFnameI="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simDIS_100to1000_full_100K.hist.root";
    }

  if(energyFlag == 1)
    {
      rootHistFnameA="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simCoulomb_full_100K.hist.root";
      rootHistFnameB="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simEbg_full_100K.hist.root";
      rootHistFnameC="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simPbg275_full_100K.hist.root";
      rootHistFnameD="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simSynrad_full_800K.hist.root";
      rootHistFnameE="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simTouschek_full_100K.hist.root";
      rootHistFnameF="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simDIS275_lowQ2_full_95K.hist.root";
      rootHistFnameG="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simDIS275_1to10_full_100K.hist.root";
      rootHistFnameH="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simDIS275_10to100_full_95K.hist.root";
      rootHistFnameI="/gpfs02/eic/bpage/home/EPIC/pfRICH/eicrecon21c/backgroundStudies/analysisRootFiles/simDIS275_100to1000_full_10K.hist.root";
    }

  f[0]=new TFile(rootHistFnameA);
  assert(f[0]->IsOpen());

  f[1]=new TFile(rootHistFnameB);
  assert(f[1]->IsOpen());

  f[2]=new TFile(rootHistFnameC);
  assert(f[2]->IsOpen());

  f[3]=new TFile(rootHistFnameD);
  assert(f[3]->IsOpen());

  f[4]=new TFile(rootHistFnameE);
  assert(f[4]->IsOpen());

  f[5]=new TFile(rootHistFnameF);
  assert(f[5]->IsOpen());

  f[6]=new TFile(rootHistFnameG);
  assert(f[6]->IsOpen());

  f[7]=new TFile(rootHistFnameH);
  assert(f[7]->IsOpen());

  f[8]=new TFile(rootHistFnameI);
  assert(f[8]->IsOpen());

}


void plotMC(int type)
{
  if(type == 0)
    cout << "Looking at Coulomb Background" << endl;

  if(type == 1)
    cout << "Looking at Electron Beam Gas Background" << endl;

  if(type == 2)
    cout << "Looking at Proton Beam Gas Background" << endl;

  if(type == 3)
    cout << "Looking at Synchrotron Background" << endl;

  if(type == 4)
    cout << "Looking at Touschek Background" << endl;

  if(type == 5)
    cout << "Looking at DIS: 1E-9 < Q2 < 1.0" << endl;

  if(type == 6)
    cout << "Looking at DIS: 1.0 < Q2 < 10.0" << endl;

  if(type == 7)
    cout << "Looking at DIS: 10.0 < Q2 < 100.0" << endl;

  if(type == 8)
    cout << "Looking at DIS: 100.0 < Q2 < 1000.0" << endl;

  c[0] = new TCanvas("c0","Simu Production Vertex",1200,900);
  c[0]->Clear();
  c[0]->Divide(3,2);

  c[1] = new TCanvas("c1","Simu End Vertex",1200,900);
  c[1]->Clear();
  c[1]->Divide(3,2);

  c[2] = new TCanvas("c2","Simu Production Vertex for Hit Particles",1000,1000);
  c[2]->Clear();
  c[2]->Divide(1,1);

  c[3] = new TCanvas("c3","Particle Hit Time",1600,600);
  c[3]->Clear();
  c[3]->Divide(2,1);

  c[4] = new TCanvas("c4","Particle Hit Wavelength",1600,600);
  c[4]->Clear();
  c[4]->Divide(2,1);

  TH2D *hA[6];
  TH2D *hB[6];
  TH2D *hC;
  TH1D *hD[6];
  TH1D *hE[6];

  hA[0]=(TH2D *)f[type]->Get("gen0VertPos1");
  hA[1]=(TH2D *)f[type]->Get("gen0VertPos2");
  hA[2]=(TH2D *)f[type]->Get("gen0VertPos3");
  hA[3]=(TH2D *)f[type]->Get("gen0VertPos4");
  hA[4]=(TH2D *)f[type]->Get("gen0VertPos5");
  hA[5]=(TH2D *)f[type]->Get("gen0VertPos6");

  hB[0]=(TH2D *)f[type]->Get("gen0EndPos1");
  hB[1]=(TH2D *)f[type]->Get("gen0EndPos2");
  hB[2]=(TH2D *)f[type]->Get("gen0EndPos3");
  hB[3]=(TH2D *)f[type]->Get("gen0EndPos4");
  hB[4]=(TH2D *)f[type]->Get("gen0EndPos5");
  hB[5]=(TH2D *)f[type]->Get("gen0EndPos6");

  hC=(TH2D *)f[type]->Get("gen0VertPosHit");

  hD[0]=(TH1D *)f[type]->Get("hitTime");
  hD[1]=(TH1D *)f[type]->Get("mcHitTime");
  hD[2]=(TH1D *)f[type]->Get("mcHitTimeWindow");
  hD[3]=(TH1D *)f[type]->Get("mcHitTimeAir");
  hD[4]=(TH1D *)f[type]->Get("mcHitTimeAcrylic");
  hD[5]=(TH1D *)f[type]->Get("mcHitTimeAerogel");

  hE[0]=(TH1D *)f[type]->Get("lambdaSpectrum");
  hE[1]=(TH1D *)f[type]->Get("mcLambdaSpectrum");
  hE[2]=(TH1D *)f[type]->Get("mcLambdaSpectrumWindow");
  hE[3]=(TH1D *)f[type]->Get("mcLambdaSpectrumAir");
  hE[4]=(TH1D *)f[type]->Get("mcLambdaSpectrumAcrylic");
  hE[5]=(TH1D *)f[type]->Get("mcLambdaSpectrumAerogel");

  for(int i=0; i<6; i++)
    {
      c[0]->cd(i+1);
      hA[i]->Draw("COLZ");
      gPad->SetLogz();
    }
  for(int i=0; i<6; i++)
    {
      c[1]->cd(i+1);
      hB[i]->Draw("COLZ");
      gPad->SetLogz();
    }

  c[2]->cd(1);
  hC->Draw("COLZ");
  gPad->SetLogz();

  c[3]->cd(1);
  hD[1]->SetLineColor(kBlack);
  hD[1]->Draw("HIST");
  hD[0]->SetLineColor(kRed);
  hD[0]->Draw("HISTSAME");
  //hD[2]->SetLineColor(kMagenta);
  //hD[2]->Scale(2.566);
  hD[2]->Draw("HISTSAME");
  c[3]->cd(2);
  hD[1]->Draw("HIST");
  hD[2]->SetLineColor(kMagenta);
  hD[2]->Draw("HISTSAME");
  hD[3]->SetLineColor(kRed);
  hD[3]->Draw("HISTSAME");
  hD[4]->SetLineColor(kGreen+2);
  hD[4]->Draw("HISTSAME");
  hD[5]->SetLineColor(kOrange);
  hD[5]->Draw("HISTSAME");

  c[4]->cd(1);
  hE[1]->SetLineColor(kBlack);
  hE[1]->Draw("HIST");
  hE[0]->SetLineColor(kRed);
  hE[0]->Draw("HISTSAME");
  c[4]->cd(2);
  hE[1]->Draw("HIST");
  hE[2]->SetLineColor(kMagenta);
  hE[2]->Draw("HISTSAME");
  hE[3]->SetLineColor(kRed);
  hE[3]->Draw("HISTSAME");
  hE[4]->SetLineColor(kGreen+2);
  hE[4]->Draw("HISTSAME");
  hE[5]->SetLineColor(kOrange);
  hE[5]->Draw("HISTSAME");
}

void plotHits(int type)
{
  if(type == 0)
    cout << "Looking at Coulomb Background" << endl;

  if(type == 1)
    cout << "Looking at Electron Beam Gas Background" << endl;

  if(type == 2)
    cout << "Looking at Proton Beam Gas Background" << endl;

  if(type == 3)
    cout << "Looking at Synchrotron Background" << endl;

  if(type == 4)
    cout << "Looking at Touschek Background" << endl;

  if(type == 5)
    cout << "Looking at DIS: 1E-9 < Q2 < 1.0" << endl;

  if(type == 6)
    cout << "Looking at DIS: 1.0 < Q2 < 10.0" << endl;

  if(type == 7)
    cout << "Looking at DIS: 10.0 < Q2 < 100.0" << endl;

  if(type == 8)
    cout << "Looking at DIS: 100.0 < Q2 < 1000.0" << endl;

  c[5] = new TCanvas("c5","Raw Hit Map",1000,1000);
  c[5]->Clear();
  c[5]->Divide(1,1);

  c[6] = new TCanvas("c6","Hit Map After QE Cut",1000,1000);
  c[6]->Clear();
  c[6]->Divide(1,1);

  c[7] = new TCanvas("c7","Spectra of Photons hitting Sensor",800,600);
  c[7]->Clear();
  c[7]->Divide(1,1);

  c[8] = new TCanvas("c8","Hits Per Event",800,600);
  c[8]->Clear();
  c[8]->Divide(1,1);

  c[9] = new TCanvas("c9","Hits in Each Event",800,600);
  c[9]->Clear();
  c[9]->Divide(1,1);

  c[10] = new TCanvas("c10","Time of Hits",800,600);
  c[10]->Clear();
  c[10]->Divide(1,1);

  c[11] = new TCanvas("c11","Random Number Test and QE Spectrum",1600,600);
  c[11]->Clear();
  c[11]->Divide(2,1);

  TH2D *hA[2];
  TH1D *hB[2];
  TH1D *hC[2];
  TH1D *hD[2];
  TH1D *hE;
  TH1D *hF;
  TH2D *hG;

  hA[0]=(TH2D *)f[type]->Get("hitMap");
  hA[1]=(TH2D *)f[type]->Get("hitMapQECut");

  hB[0]=(TH1D *)f[type]->Get("lambdaSpectrum");
  hB[1]=(TH1D *)f[type]->Get("lambdaSpectrumQECut");

  hC[0]=(TH1D *)f[type]->Get("nHits");
  hC[1]=(TH1D *)f[type]->Get("nHitsQECut");

  hD[0]=(TH1D *)f[type]->Get("nHitsseries");
  hD[1]=(TH1D *)f[type]->Get("nHitsseriesQECut");

  hE=(TH1D *)f[type]->Get("hitTime");

  hF=(TH1D *)f[type]->Get("testRandom");
  hG=(TH2D *)f[type]->Get("qeCurve");

  c[5]->cd(1);
  hA[0]->Draw("COLZ");
  gPad->SetLogz();

  c[6]->cd(1);
  hA[1]->Draw("COLZ");
  gPad->SetLogz();

  c[7]->cd(1);
  hB[0]->Draw("HIST");
  hB[1]->SetLineColor(kRed);
  hB[1]->Draw("HISTSAME");

  c[8]->cd(1);
  hC[0]->Draw("HIST");
  hC[1]->SetLineColor(kRed);
  hC[1]->Draw("HISTSAME");
  gPad->SetLogy();

  c[9]->cd(1);
  hD[0]->Draw("HIST");
  hD[1]->SetLineColor(kRed);
  hD[1]->Draw("HISTSAME");
  gPad->SetLogy();

  c[10]->cd(1);
  hE->Draw("HIST");
  gPad->SetLogy();

  c[11]->cd(1);
  hF->Draw("HIST");

  c[11]->cd(2);
  hG->Draw("COLZ");

}


void plotSummary()
{
  double secondsForFb = 0.;
  if(energyFlag == 0)
    secondsForFb = (41*1E9)/(184000.0);
  if(energyFlag == 1)
    secondsForFb = (50*1E9)/(500000.0);
  
  if(energyFlag == 0)
    {
      cout << "Find Total Hits on Photocathode for 1fb^-1 Integrated Luminosity at 10x100" << endl;
      cout << endl;
      cout << "Total 10x100 DIS Cross Section = 41 microbarn" << endl;
      cout << "   1E-9 < Q2 < 1  = 40.14 microbarn" << endl;
      cout << "   1 < Q2 < 10     = 0.59 microbarn" << endl;
      cout << "   10 < Q2 < 100   = 4.01E-2 microbarn" << endl;
      cout << "   100 < Q2 < 1000 = 1.22E-3 microbarn" << endl;
      cout << "10x100 DIS Rate = 184 KHz" << endl;
      cout << "Run Time Required to Reach 1fb^-1 Integrated Luminosity = " << (41*1E9)/(184000.0) << " seconds (" << ((41*1E9)/184000.0)/(60*60*24) << " days)" << endl;
      cout << endl;
      cout << "Event Rates: " << endl;
      cout << "   Synchrotron                        = 13277000 KHz" << endl;
      cout << "   Electron Beam Background (Brem)    = 3177.25 KHz" << endl;
      cout << "   Electron Beam Background (Coulomb) = 29.56 KHz" << endl;
      cout << "   Touschek Background                = 233.5 KHz" << endl;
      cout << "   Hadron Beam Background             = 31.9 KHz" << endl;
      cout << endl;
      cout << "   DIS 1E-9 < Q2 < 1                  = 181.16 KHz" << endl;
      cout << "   DIS 1 < Q2 < 10                    = 2.65 KHz" << endl;
      cout << "   DIS 10 < Q2 < 100                  = 0.18 KHz" << endl;
      cout << "   DIS 100 < Q2 < 1000                = 0.01 KHz" << endl;
    }

  if(energyFlag == 1)
    {
      cout << "Find Total Hits on Photocathode for 1fb^-1 Integrated Luminosity at 10x275" << endl;
      cout << endl;
      cout << "Total 10x275 DIS Cross Section = 50 microbarn" << endl;
      cout << "   1E-9 < Q2 < 1  = 48.53 microbarn" << endl;
      cout << "   1 < Q2 < 10     = 0.74 microbarn" << endl;
      cout << "   10 < Q2 < 100   = 5.82E-2 microbarn" << endl;
      cout << "   100 < Q2 < 1000 = 2.30E-3 microbarn" << endl;
      cout << "10x275 DIS Rate = 500 KHz" << endl;
      cout << "Run Time Required to Reach 1fb^-1 Integrated Luminosity = " << (50*1E9)/(500000.0) << " seconds (" << ((50*1E9)/500000.0)/(60*60*24) << " days)" << endl;
      cout << endl;
      cout << "Event Rates: " << endl;
      cout << "   Synchrotron                        = 13277000 KHz" << endl;
      cout << "   Electron Beam Background (Brem)    = 3177.25 KHz" << endl;
      cout << "   Electron Beam Background (Coulomb) = 29.56 KHz" << endl;
      cout << "   Touschek Background                = 233.5 KHz" << endl;
      cout << "   Hadron Beam Background             = 32.6 KHz" << endl;
      cout << endl;
      cout << "   DIS 1E-9 < Q2 < 1                  = 491.87 KHz" << endl;
      cout << "   DIS 1 < Q2 < 10                    = 7.52 KHz" << endl;
      cout << "   DIS 10 < Q2 < 100                  = 0.59 KHz" << endl;
      cout << "   DIS 100 < Q2 < 1000                = 0.02 KHz" << endl;
    }

  TH2D *bgHitMapQECut = new TH2D("bgHitMapQECut","Background Hits / 1 fb^-1;X [cm];Y [cm]",650,-650.,650.,650,-650.,650.);
  TH2D *bgHitMapQECut_1cm2 = new TH2D("bgHitMapQECut_1cm2","Background Hits (integrated 1 cm^2) / 1 fb^-1;X [cm];Y [cm]",650,-650.,650.,650,-650.,650.);
  TH2D *bgHitMapQECut_full = new TH2D("bgHitMapQECut_full","Background Hits (integrated 1 cm^2) / 1 fb^-1;X [cm];Y [cm]",650,-650.,650.,650,-650.,650.);
  TH1D *bgHitsPerCM2Freq = new TH1D("bgHitsPerCM2Freq","",10000,0.0,500.0);
  TH1D *bgHitsPerCM2PerSecFreq = new TH1D("bgHitsPerCM2PerSecFreq","",10000,0.0,50.0);

  TH2D *sigHitMapQECut = new TH2D("sigHitMapQECut","",650,-650.,650.,650,-650.,650.);
  TH2D *sigHitMapQECut_1cm2 = new TH2D("sigHitMapQECut_1cm2","",650,-650.,650.,650,-650.,650.);
  TH2D *sigHitMapQECut_full = new TH2D("sigHitMapQECut_full","",650,-650.,650.,650,-650.,650.);
  TH1D *sigHitsPerCM2Freq = new TH1D("sigHitsPerCM2Freq","",10000,0.0,500.0);
  TH1D *sigHitsPerCM2PerSecFreq = new TH1D("sigHitsPerCM2PerSecFreq","",10000,0.0,50.0);

  TH2D *totHitMapQECut = new TH2D("totHitMapQECut","",650,-650.,650.,650,-650.,650.);
  TH2D *totHitMapQECut_1cm2 = new TH2D("totHitMapQECut_1cm2","",650,-650.,650.,650,-650.,650.);
  TH2D *totHitMapQECut_full = new TH2D("totHitMapQECut_full","",650,-650.,650.,650,-650.,650.);
  TH1D *totHitsPerCM2Freq = new TH1D("totHitsPerCM2Freq","",10000,0.0,500.0);
  TH1D *totHitsPerCM2PerSecFreq = new TH1D("totHitsPerCM2PerSecFreq","",10000,0.0,50.0);

  TH2D *hA[5];
  for(int i=0; i<5; i++)
    {
      hA[i]=(TH2D *)f[i]->Get("hitMapQECut");
    }

  TH2D *sync=(TH2D *)f[3]->Get("hitMap"); // Hit map before QE Cut for Synchotron bkgd
  TH2D *ebgSync=(TH2D *)hA[1]->Clone("ebgSync");

  TH2D *hB[4];
  for(int i=0; i<4; i++)
    {
      hB[i]=(TH2D *)f[i+5]->Get("hitMapQECut");
    }

  // Scale Factors (= (Rate * Time for 1fb^-1) / Events Run)
  double cou = 0.;
  double ebg = 0.;
  double pbg = 0.;
  double syn = 0.;
  double tou = 0.;
  if(energyFlag == 0)
    {
      cou = (29560.0*secondsForFb)/100000.0;
      ebg = (3177250.0*secondsForFb)/100000.0;
      pbg = (31900.0*secondsForFb)/100000.0;
      syn = (13277000000.0*secondsForFb)/800000.0;
      tou = (233500.0*secondsForFb)/100000.0;
    }
  if(energyFlag == 1)
    {
      cou = (29560.0*secondsForFb)/100000.0;
      ebg = (3177250.0*secondsForFb)/100000.0;
      pbg = (32600.0*secondsForFb)/100000.0;
      syn = (13277000000.0*secondsForFb)/800000.0;
      tou = (233500.0*secondsForFb)/100000.0;
    }
  double sf[5]={cou,ebg,pbg,syn,tou};

  for(int i=0; i<5; i++)
    {
      if(i != 3)
	{
	  hA[i]->Scale(sf[i]);
	  bgHitMapQECut->Add(hA[i]);
	}
    }

  // Treat Synchotron contribution separatedly as there are too few hits 
  // Take Raw number of synchotron hits in det, apply 1fb^-1 scale factor, apply QE survival fraction of 20%
  // Scale hit map from ebg to expected synchotron number and add to the 
  double synScale = (1.0*sync->GetEntries()/(1.0*ebgSync->GetEntries()))*syn*0.2;
  ebgSync->Scale(synScale);
  bgHitMapQECut->Add(ebgSync);
  cout << "synScale = " << synScale << endl;

  double dis1 = 0.;
  double dis2 = 0.;
  double dis3 = 0.;
  double dis4 = 0.;
  if(energyFlag == 0)
    {
      dis1 = (181160.0*secondsForFb)/100000.0;
      dis2 = (2650.0*secondsForFb)/100000.0;
      dis3 = (180.0*secondsForFb)/100000.0;
      dis4 = (10.0*secondsForFb)/100000.0;
    }
  if(energyFlag == 1)
    {
      dis1 = (491870.0*secondsForFb)/95000.0;
      dis2 = (7520.0*secondsForFb)/100000.0;
      dis3 = (590.0*secondsForFb)/95000.0;
      dis4 = (20.0*secondsForFb)/10000.0;
    }
  double sfSig[4]={dis1,dis2,dis3,dis4};

  for(int i=0; i<4; i++)
    {
      hB[i]->Scale(sfSig[i]);
      sigHitMapQECut->Add(hB[i]);
    }

  totHitMapQECut->Add(bgHitMapQECut);
  totHitMapQECut->Add(sigHitMapQECut);

  c[12] = new TCanvas("c12","Background Summed QE Cut Hit Map",1000,1000);
  c[12]->Clear();
  c[12]->Divide(1,1);

  c[13] = new TCanvas("c13","Background Summed QE Cut Hit Map: 1 cm Pixels",1000,1000);
  c[13]->Clear();
  c[13]->Divide(1,1);

  c[14] = new TCanvas("c14","Background Summed QE Cut Hit Map: Full HRPPD",1000,1000);
  c[14]->Clear();
  c[14]->Divide(1,1);

  c[15] = new TCanvas("c15","Hits/fb^-1 on 1 cm Pixel Distribution (Background)",800,600);
  c[15]->Clear();
  c[15]->Divide(1,1);

  c[16] = new TCanvas("c16","Hits/Sec on 1 cm Pixel Distribution (Background)",800,600);
  c[16]->Clear();
  c[16]->Divide(1,1);

  c[17] = new TCanvas("c17","DIS Summed QE Cut Hit Map",1000,1000);
  c[17]->Clear();
  c[17]->Divide(1,1);

  c[18] = new TCanvas("c18","DIS Summed QE Cut Hit Map: 1 cm Pixels",1000,1000);
  c[18]->Clear();
  c[18]->Divide(1,1);

  c[19] = new TCanvas("c19","DIS Summed QE Cut Hit Map: Full HRPPD",1000,1000);
  c[19]->Clear();
  c[19]->Divide(1,1);

  c[20] = new TCanvas("c20","Hits/fb^-1 on 1 cm Pixel Distribution (DIS)",800,600);
  c[20]->Clear();
  c[20]->Divide(1,1);

  c[21] = new TCanvas("c21","Hits/Sec on 1 cm Pixel Distribution (DIS)",800,600);
  c[21]->Clear();
  c[21]->Divide(1,1);

  c[22] = new TCanvas("c22","Total Summed QE Cut Hit Map",1000,1000);
  c[22]->Clear();
  c[22]->Divide(1,1);

  c[23] = new TCanvas("c23","Total Summed QE Cut Hit Map: 1 cm Pixels",1000,1000);
  c[23]->Clear();
  c[23]->Divide(1,1);

  c[24] = new TCanvas("c24","Total Summed QE Cut Hit Map: Full HRPPD",1000,1000);
  c[24]->Clear();
  c[24]->Divide(1,1);

  c[25] = new TCanvas("c25","Hits/fb^-1 on 1 cm Pixel Distribution (Total)",800,600);
  c[25]->Clear();
  c[25]->Divide(1,1);

  c[26] = new TCanvas("c26","Hits/Sec on 1 cm Pixel Distribution (Total)",800,600);
  c[26]->Clear();
  c[26]->Divide(1,1);

  double totalBackground = 0.;
  double totalSignal = 0.;
  int startX[68] = {176, 237, 299, 360, 421, 115, 176, 237, 299, 360, 421, 482, 54, 115, 176, 237, 299, 360, 421, 482, 544, 54, 115, 176, 237, 299, 360, 421, 482, 544, 54, 115, 176, 237, 380, 441, 502, 564, 54, 115, 176, 237, 299, 360, 421, 482, 544, 54, 115, 176, 237, 299, 360, 421, 482, 544, 115, 176, 237, 299, 360, 421, 482, 176, 237, 299, 360, 421};
  int startY[68] = {54, 54, 54, 54, 54, 115, 115, 115, 115, 115, 115, 115, 176, 176, 176, 176, 176, 176, 176, 176, 176, 237, 237, 237, 237, 237, 237, 237, 237, 237, 299, 299, 299, 299, 299, 299, 299, 299, 360, 360, 360, 360, 360, 360, 360, 360, 360, 421, 421, 421, 421, 421, 421, 421, 421, 421, 482, 482, 482, 482, 482, 482, 482, 544, 544, 544, 544, 544};
  for(int hrppd=0; hrppd<68; hrppd++)
    {
      double hrppdSumBG = 0.;
      double hrppdSumSig = 0.;
      for(int i=0; i<11; i++)
	{
	  int loopStartX = startX[hrppd] + 5*i;
	  for(int j=0; j<11; j++)
	    {
	      int loopStartY = startY[hrppd] + 5*j;

	      //if(i==0 && j==0)
	      //cout << "Start X and Y: " << loopStartX << " " << loopStartY << endl;
	      
	      // Loop over 5x5 section of Histogram
	      double sumBG = 0.0;
	      double sumSig = 0.0;
	      for(int ii=loopStartX; ii<loopStartX+5; ii++)
		{
		  for(int jj=loopStartY; jj<loopStartY+5; jj++)
		    {
		      //if(i==0 && j==0)
		      //cout << ii << " " << jj << " " << bgHitMapQECut->GetBinContent(ii,jj) << endl;
		      sumBG += bgHitMapQECut->GetBinContent(ii,jj);
		      sumSig += sigHitMapQECut->GetBinContent(ii,jj);
		      hrppdSumBG += bgHitMapQECut->GetBinContent(ii,jj);
		      hrppdSumSig += sigHitMapQECut->GetBinContent(ii,jj);
		      totalBackground += bgHitMapQECut->GetBinContent(ii,jj);
		      totalSignal += sigHitMapQECut->GetBinContent(ii,jj);
		    }
		}
	      
	      //double bgChargePerCM2 = sumBG*(1.602E-19)*100000.0;
	      //bgChargePerCM2Freq->Fill(bgChargePerCM2);
	      double bgHitsPerCM2 = sumBG/1E8;
	      double bgHitsPerCM2PerSec = (sumBG/secondsForFb)/1E4;
	      bgHitsPerCM2Freq->Fill(bgHitsPerCM2);
	      bgHitsPerCM2PerSecFreq->Fill(bgHitsPerCM2PerSec);

	      //double sigChargePerCM2 = sumSig*(1.602E-19)*100000.0;
	      //sigChargePerCM2Freq->Fill(sigChargePerCM2);
	      double sigHitsPerCM2 = sumSig/1E8;
	      double sigHitsPerCM2PerSec = (sumSig/secondsForFb)/1E4;
	      sigHitsPerCM2Freq->Fill(sigHitsPerCM2);
	      sigHitsPerCM2PerSecFreq->Fill(sigHitsPerCM2PerSec);

	      totHitsPerCM2Freq->Fill(bgHitsPerCM2+sigHitsPerCM2);
	      totHitsPerCM2PerSecFreq->Fill(bgHitsPerCM2PerSec+sigHitsPerCM2PerSec);

	      for(int ii=loopStartX; ii<loopStartX+5; ii++)
		{
		  for(int jj=loopStartY; jj<loopStartY+5; jj++)
		    {
		      //if(i==0 && j==0)
		      //cout << ii << " " << jj << " " << sum << endl;
		      bgHitMapQECut_1cm2->SetBinContent(ii,jj,sumBG);
		      sigHitMapQECut_1cm2->SetBinContent(ii,jj,sumSig);
		      totHitMapQECut_1cm2->SetBinContent(ii,jj,sumBG+sumSig);
		    }
		}
	    }
	}

      for(int i=0; i<11; i++)
	{
	  int loopStartX = startX[hrppd] + 5*i;
	  for(int j=0; j<11; j++)
	    {
	      int loopStartY = startY[hrppd] + 5*j;
	      
	      // Loop over 5x5 section of Histogram
	      for(int ii=loopStartX; ii<loopStartX+5; ii++)
		{
		  for(int jj=loopStartY; jj<loopStartY+5; jj++)
		    {
		      bgHitMapQECut_full->SetBinContent(ii,jj,hrppdSumBG);
		      sigHitMapQECut_full->SetBinContent(ii,jj,hrppdSumSig);
		      totHitMapQECut_full->SetBinContent(ii,jj,hrppdSumBG+hrppdSumSig);
		    }
		}
	    }
	}
    }

  cout << "Total Number of Background Hits in pfRICH for 1 fb^-1 = " << totalBackground << " (" << totalBackground/secondsForFb << " per second)" << endl;
  cout << "Total Number of Signal Hits in pfRICH for 1 fb^-1 = " << totalSignal << " (" << totalSignal/secondsForFb << " per second)" << endl;

  c[12]->cd(1);
  bgHitMapQECut->Draw("COLZ");
  gPad->SetLogz();

  c[13]->cd(1);
  bgHitMapQECut_1cm2->Draw("COLZ");
  gPad->SetLogz();

  c[14]->cd(1);
  bgHitMapQECut_full->Draw("COLZ");
  gPad->SetLogz();

  c[15]->cd(1);
  bgHitsPerCM2Freq->Draw("HIST");

  c[16]->cd(1);
  bgHitsPerCM2PerSecFreq->Draw("HIST");

  c[17]->cd(1);
  sigHitMapQECut->Draw("COLZ");
  gPad->SetLogz();

  c[18]->cd(1);
  sigHitMapQECut_1cm2->Draw("COLZ");
  gPad->SetLogz();

  c[19]->cd(1);
  sigHitMapQECut_full->Draw("COLZ");
  gPad->SetLogz();

  c[20]->cd(1);
  sigHitsPerCM2Freq->Draw("HIST");

  c[21]->cd(1);
  sigHitsPerCM2PerSecFreq->Draw("HIST");

  c[22]->cd(1);
  totHitMapQECut->Draw("COLZ");
  gPad->SetLogz();

  c[23]->cd(1);
  totHitMapQECut_1cm2->Draw("COLZ");
  gPad->SetLogz();

  c[24]->cd(1);
  totHitMapQECut_full->Draw("COLZ");
  gPad->SetLogz();

  c[25]->cd(1);
  totHitsPerCM2Freq->Draw("HIST");

  c[26]->cd(1);
  totHitsPerCM2PerSecFreq->Draw("HIST");
}
