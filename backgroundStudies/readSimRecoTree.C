// Read Reconstruction Tree

TChain *mychain;
TCanvas *pc0;
TCanvas *pc1;
TCanvas *pc2;
TCanvas *pc3;

TH2D *phitMap;
TH2D *phitMapQECut;
TH1D *phitTime;
TH1D *phitTimeQECut;

TH2D *pgen0VertPos1;
TH2D *pgen0VertPos2;
TH2D *pgen0VertPos3;
TH2D *pgen0VertPos4;

double lambda(double E)
{
  double wl = -1.0;
  // Calc Photon Wavelength from Deposited Energy
  wl = 1239.8/E;

  return wl;
}

double qeCut(double lambda, bool useSafety = true)
{
  // Put in QE
  double wavelengthStep = 20.0;
  double qe[26] = {0.25, 0.26, 0.27, 0.30, 0.32, 0.35, 0.36, 0.36, 0.36, 0.36, 0.37, 0.35, 0.30, 0.27, 0.24, 0.20, 0.18, 0.15, 0.13, 0.11, 0.10, 0.09, 0.08, 0.07, 0.05, 0.05}; // Start at wavelenght = 160 nm, progress in 20 nm steps
  int loIndex = -1;
  int hiIndex = -1;
  double workingQE = -1.0;
  
  if(lambda > 160.0 && lambda < 660.0)
    {
      if(lambda < 180.0)
	{
	  loIndex = 0;
	  hiIndex = 1;
	}
      else
	{
	  //bool stop = false;
	  for(unsigned int j=1; j<26; j++)
	    {
	      double tmpWavelength = 160.0 + wavelengthStep*j; // 190
	      if(tmpWavelength > lambda)// && !stop)
		{
		  hiIndex = j;
		  loIndex = j-1;
		  break;
		}
	    }
	}
      
      // Find QE for Specific Wavelength (linear interpolation) 
      double slope = (qe[hiIndex]-qe[loIndex])/20.0;
      double intercept = qe[loIndex] - slope*(160.0 + wavelengthStep*loIndex);

      workingQE = slope*lambda + intercept;
      if(useSafety)
	workingQE = workingQE*(30.0/37.0);

      return workingQE;
    }

  return workingQE;
}


void readSimRecoTree(TString infile)
{
  //Input
  mychain = new TChain("events");
  mychain->Add(infile);

  // Persistent Histograms
  pc0 = new TCanvas("pc0","Raw Hit Map",1000,1000);
  pc1 = new TCanvas("pc1","Hit Map QE Cut",1000,1000);
  pc2 = new TCanvas("pc2","Hit Time",800,600);
  pc3 = new TCanvas("pc3","Simu Prodcution Vertex",1000,1000);

  phitMap = new TH2D("phitMap","",325,-650.,650.,325,-650.,650.);
  phitMapQECut = new TH2D("phitMapQECut","",325,-650.,650.,325,-650.,650.);
  phitTime = new TH1D("phitTime","",40000,-2000.,2000.);
  phitTimeQECut = new TH1D("phitTimeQECut","",40000,-2000.,2000.);

  pgen0VertPos1 = new TH2D("pgen0VertPos1","",25000,-100000.,100000.,1000,-5000.,5000.);
  pgen0VertPos2 = new TH2D("pgen0VertPos2","",25000,-10000.,10000.,1000,-2500.,2500.);
  pgen0VertPos3 = new TH2D("pgen0VertPos3","",25000,-2000.,-1000.,1000,-1500.,1500.);
  pgen0VertPos4 = new TH2D("pgen0VertPos4","",25000,-1690.,-1670.,1000,-1500.,1500.);
}

void plotMCPoints()
{
  
  // TTreeReader
  TTreeReader tree_reader(mychain);

  TTreeReaderArray<int> mcGenStatus = {tree_reader, "MCParticles.generatorStatus"};
  TTreeReaderArray<int> mcSimStatus = {tree_reader, "MCParticles.simulatorStatus"};
  TTreeReaderArray<double> vertPosX = {tree_reader, "MCParticles.vertex.x"};
  TTreeReaderArray<double> vertPosY = {tree_reader, "MCParticles.vertex.y"};
  TTreeReaderArray<double> vertPosZ = {tree_reader, "MCParticles.vertex.z"};
  TTreeReaderArray<double> endPosX = {tree_reader, "MCParticles.endpoint.x"};
  TTreeReaderArray<double> endPosY = {tree_reader, "MCParticles.endpoint.y"};
  TTreeReaderArray<double> endPosZ = {tree_reader, "MCParticles.endpoint.z"};
  TTreeReaderArray<double> momX = {tree_reader, "MCParticles.momentum.x"};
  TTreeReaderArray<double> momY = {tree_reader, "MCParticles.momentum.y"};
  TTreeReaderArray<double> momZ = {tree_reader, "MCParticles.momentum.z"};
  TTreeReaderArray<float> mcTime = {tree_reader, "MCParticles.time"};
  TTreeReaderArray<int> pdg = {tree_reader, "MCParticles.PDG"};

  TH2D *gen0VertPos1 = new TH2D("gen0VertPos1","",25000,-100000.,100000.,1000,-5000.,5000.);
  TH2D *gen0VertPos2 = new TH2D("gen0VertPos2","",25000,-10000.,10000.,1000,-2500.,2500.);
  TH2D *gen0VertPos3 = new TH2D("gen0VertPos3","",25000,-2000.,2000.,1000,-1500.,1500.);
  TH2D *gen0VertPos4 = new TH2D("gen0VertPos4","",25000,-2000.,-1000.,1000,-1500.,1500.);

  TH2D *gen0EndPos1 = new TH2D("gen0EndPos1","",25000,-100000.,100000.,1000,-5000.,5000.);
  TH2D *gen0EndPos2 = new TH2D("gen0EndPos2","",25000,-10000.,10000.,1000,-2500.,2500.);
  TH2D *gen0EndPos3 = new TH2D("gen0EndPos3","",25000,-2000.,-1000.,1000,-1500.,1500.);
  TH2D *gen0EndPos4 = new TH2D("gen0EndPos4","",25000,-1690.,-1670.,1000,-1500.,1500.);
  
  TH2D *gen0VertPosHit = new TH2D("gen0VertPosHit","",25000,-2000.,-1000.,1000,-1500.,1500.);

  int NEVENTS = 0;
  while(tree_reader.Next()) {

    if(NEVENTS%100 == 0) cout << "Events Processed: " << NEVENTS << endl;
    
    // Find 
    for(unsigned int i=0; i<mcGenStatus.GetSize(); i++)
      {
	//cout << i << " " << mcGenStatus[i] << " " << vertPosZ[i] << endl;
	if(mcGenStatus[i] == 0) 
	  {
	    gen0VertPos1->Fill(vertPosZ[i],vertPosY[i]);
	    gen0VertPos2->Fill(vertPosZ[i],vertPosY[i]);
	    gen0VertPos3->Fill(vertPosZ[i],vertPosY[i]);
	    gen0VertPos4->Fill(vertPosZ[i],vertPosY[i]);

	    gen0EndPos1->Fill(endPosZ[i],endPosY[i]);
	    gen0EndPos2->Fill(endPosZ[i],endPosY[i]);
	    gen0EndPos3->Fill(endPosZ[i],endPosY[i]);
	    gen0EndPos4->Fill(endPosZ[i],endPosY[i]);

	    if(endPosZ[i] < -1680.7 && endPosZ[i] > -1680.9) gen0VertPosHit->Fill(vertPosZ[i],vertPosY[i]);
	  }
      }

    NEVENTS++;
  }

  TLine *lhit = new TLine(-1680.81,-1500.,-1680.81,1500.);

  // Plot
  TCanvas *c0 = new TCanvas("c0","Simu Production Vertex",1000,1000);
  c0->Clear();
  c0->Divide(2,2);

  c0->cd(1);
  gen0VertPos1->Draw("COLZ");
  c0->cd(2);
  gen0VertPos2->Draw("COLZ");
  c0->cd(3);
  gen0VertPos3->Draw("COLZ");
  c0->cd(4);
  gen0VertPos4->Draw("COLZ");
  lhit->Draw("SAME");

  TCanvas *c1 = new TCanvas("c1","Simu End Vertex",1000,1000);
  c1->Clear();
  c1->Divide(2,2);

  c1->cd(1);
  gen0EndPos1->Draw("COLZ");
  c1->cd(2);
  gen0EndPos2->Draw("COLZ");
  c1->cd(3);
  gen0EndPos3->Draw("COLZ");
  c1->cd(4);
  gen0EndPos4->Draw("COLZ");
  lhit->Draw("SAME");

  TCanvas *c2 = new TCanvas("c2","Simu Production Vertex With End in HRPPD",1000,1000);
  c2->Clear();
  c2->Divide(1,1);

  c2->cd(1);
  gen0VertPosHit->Draw("COLZ");
  lhit->Draw("SAME");
}


void plotHits()
{
  // TTreeReader
  TTreeReader tree_reader(mychain);

  // Get Hit Info
  TTreeReaderArray<double> hitX = {tree_reader, "PFRICHHits.position.x"};
  TTreeReaderArray<double> hitY = {tree_reader, "PFRICHHits.position.y"};
  TTreeReaderArray<double> hitZ = {tree_reader, "PFRICHHits.position.z"};
  TTreeReaderArray<float> hitE = {tree_reader, "PFRICHHits.eDep"};
  TTreeReaderArray<float> hitT = {tree_reader, "PFRICHHits.time"};

  // Histograms
  TH1D *nHits = new TH1D("nHits","",2000,0.,2000.);
  TH1D *nHitsseries = new TH1D("nHitsseries","",2000,0.,2000.);
  TH1D *nHitsQECut = new TH1D("nHitsQECut","",2000,0.,2000.);
  TH1D *nHitsseriesQECut = new TH1D("nHitsseriesQECut","",2000,0.,2000.);
  TH2D *hitMap = new TH2D("hitMap","",650,-650.,650.,650,-650.,650.);
  TH2D *hitMapQECut = new TH2D("hitMapQECut","",650,-650.,650.,650,-650.,650.);
  TH1D *hitTime = new TH1D("hitTime","",40000,-2000.,2000.);
  TH1D *lambdaSpectrum = new TH1D("lambdaSpectrum","",1000,0.,1000.);
  TH1D *lambdaSpectrumQECut = new TH1D("lambdaSpectrumQECut","",1000,0.,1000.);
  TH1D *testRandom = new TH1D("testRandom","",1000,0.,1.);
  TH2D *qeCurve = new TH2D("qeCurve","",1000,0.,1000.,1000,0.,1.);

  // Loop Through Events
  TRandom3 r;
  int NEVENTS = 0;
  //int HITEVENTS = 0;
  //int HITEVENTSQECUT = 0;
  while(tree_reader.Next()) {

    if(NEVENTS%100 == 0) cout << "Events Processed: " << NEVENTS << endl;

    int hits = 0;
    int hitsQE = 0;
    for(unsigned int i=0; i<hitX.GetSize(); i++)
      {
	hitMap->Fill(hitX[i],hitY[i]);
	hits++;

	hitTime->Fill(hitT[i]);

	// Find Hit Photon Wavelength
	double wl = lambda(1e9*hitE[i]);
	lambdaSpectrum->Fill(wl);

	// Find QE for This Wavelength and Cut
	bool kill = false;
	double workingQE = qeCut(wl);

	auto rn = r.Rndm();
	if(rn > workingQE) kill = true;

	testRandom->Fill(rn);
	qeCurve->Fill(wl,workingQE);

	if(!kill)
	  {
	    hitMapQECut->Fill(hitX[i],hitY[i]);
	    lambdaSpectrumQECut->Fill(wl);
	    hitsQE++;
	  }
      }

    nHits->Fill(hits);
    nHitsseries->Fill(NEVENTS+1,hits);
    nHitsQECut->Fill(hitsQE);
    nHitsseriesQECut->Fill(NEVENTS+1,hitsQE);

    NEVENTS++;
  }

  // Plot
  TCanvas *c0 = new TCanvas("c0","Raw Hit Map",1000,1000);
  c0->Clear();
  c0->Divide(1,1);

  c0->cd(1);
  hitMap->Draw("COLZ");

  TCanvas *c1 = new TCanvas("c1","Spectra of Photons hitting Sensor",800,600);
  c1->Clear();
  c1->Divide(1,1);

  c1->cd(1);
  lambdaSpectrum->Draw("HIST");
  lambdaSpectrumQECut->SetLineColor(kRed);
  lambdaSpectrumQECut->Draw("HISTSAME");

  TCanvas *c2 = new TCanvas("c2","Hit Map After QE Cut",1000,1000);
  c2->Clear();
  c2->Divide(1,1);

  c2->cd(1);
  hitMapQECut->Draw("COLZ");

  TCanvas *c3 = new TCanvas("c3","Hits Per Event",800,600);
  c3->Clear();
  c3->Divide(1,1);

  c3->cd(1);
  nHits->Draw("HIST");
  nHitsQECut->SetLineColor(kRed);
  nHitsQECut->Draw("HISTSAME");

  TCanvas *c4 = new TCanvas("c4","Hits in Each Event",800,600);
  c4->Clear();
  c4->Divide(1,1);

  c4->cd(1);
  nHitsseries->Draw("HIST");
  nHitsseriesQECut->SetLineColor(kRed);
  nHitsseriesQECut->Draw("HISTSAME");

  TCanvas *c5 = new TCanvas("c5","Time of Hits",800,600);
  c5->Clear();
  c5->Divide(1,1);

  c5->cd(1);
  hitTime->Draw("HIST");
  

  TCanvas *c11 = new TCanvas("c11","Random Number Test and QE Spectrum",1600,600);
  c11->Clear();
  c11->Divide(2,1);

  c11->cd(1);
  testRandom->Draw("HIST");

  c11->cd(2);
  qeCurve->Draw("COLZ");
}


void plotEvent(int eveNum)
{
  // TTreeReader
  TTreeReader tree_reader(mychain);

  // Get Hit Info
  TTreeReaderArray<double> hitX = {tree_reader, "PFRICHHits.position.x"};
  TTreeReaderArray<double> hitY = {tree_reader, "PFRICHHits.position.y"};
  TTreeReaderArray<double> hitZ = {tree_reader, "PFRICHHits.position.z"};
  TTreeReaderArray<float> hitE = {tree_reader, "PFRICHHits.eDep"};
  TTreeReaderArray<float> hitT = {tree_reader, "PFRICHHits.time"};

  // Get MCPart Info
  TTreeReaderArray<int> mcGenStatus = {tree_reader, "MCParticles.generatorStatus"};
  TTreeReaderArray<int> mcSimStatus = {tree_reader, "MCParticles.simulatorStatus"};
  TTreeReaderArray<double> vertPosX = {tree_reader, "MCParticles.vertex.x"};
  TTreeReaderArray<double> vertPosY = {tree_reader, "MCParticles.vertex.y"};
  TTreeReaderArray<double> vertPosZ = {tree_reader, "MCParticles.vertex.z"};
  TTreeReaderArray<double> endPosX = {tree_reader, "MCParticles.endpoint.x"};
  TTreeReaderArray<double> endPosY = {tree_reader, "MCParticles.endpoint.y"};
  TTreeReaderArray<double> endPosZ = {tree_reader, "MCParticles.endpoint.z"};
  TTreeReaderArray<double> momX = {tree_reader, "MCParticles.momentum.x"};
  TTreeReaderArray<double> momY = {tree_reader, "MCParticles.momentum.y"};
  TTreeReaderArray<double> momZ = {tree_reader, "MCParticles.momentum.z"};
  TTreeReaderArray<float> mcTime = {tree_reader, "MCParticles.time"};
  TTreeReaderArray<int> pdg = {tree_reader, "MCParticles.PDG"};

  phitMap->Reset();
  phitMapQECut->Reset();
  phitTime->Reset();
  phitTimeQECut->Reset();
  pgen0VertPos1->Reset();
  pgen0VertPos2->Reset();
  pgen0VertPos3->Reset();
  pgen0VertPos4->Reset();

  // Loop Through Events
  TRandom3 r;
  int NEVENTS = 0;
  while(tree_reader.Next()) {

    //if(NEVENTS%100 == 0) cout << "Events Processed: " << NEVENTS << endl;
    if(NEVENTS == eveNum)
      {
	for(unsigned int i=0; i<hitX.GetSize(); i++)
	  {
	    phitMap->Fill(hitX[i],hitY[i]);
	    
	    phitTime->Fill(hitT[i]);
	    
	    // Find Hit Photon Wavelength
	    double wl = lambda(1e9*hitE[i]);
	    
	    // Find QE for This Wavelength and Cut
	    bool kill = false;
	    double workingQE = qeCut(wl);
	    
	    auto rn = r.Rndm();
	    if(rn > workingQE) kill = true;
	    
	    if(!kill)
	      {
		phitMapQECut->Fill(hitX[i],hitY[i]);
		phitTimeQECut->Fill(hitT[i]);
	      }
	  }

	for(unsigned int i=0; i<mcGenStatus.GetSize(); i++)
	  {
	    //cout << i << " " << mcGenStatus[i] << " " << vertPosZ[i] << endl;
	    if(mcGenStatus[i] == 0) 
	      {
		pgen0VertPos1->Fill(vertPosZ[i],vertPosY[i]);
		pgen0VertPos2->Fill(vertPosZ[i],vertPosY[i]);
		pgen0VertPos3->Fill(vertPosZ[i],vertPosY[i]);
		pgen0VertPos4->Fill(vertPosZ[i],vertPosY[i]);
	      }
	  }
      }
	
    NEVENTS++;
  }

  // Plot
  pc0->Clear();
  pc0->Divide(1,1);

  pc0->cd(1);
  phitMap->Draw("COLZ");

  pc1->Clear();
  pc1->Divide(1,1);

  pc1->cd(1);
  phitMapQECut->Draw("COLZ");

  pc2->Clear();
  pc2->Divide(1,1);

  pc2->cd(1);
  phitTime->Draw("HIST");
  phitTimeQECut->SetLineColor(kRed);
  phitTimeQECut->Draw("HISTSAME");

  pc3->Clear();
  pc3->Divide(2,2);

  pc3->cd(1);
  pgen0VertPos1->Draw("COLZ");
  pc3->cd(2);
  pgen0VertPos2->Draw("COLZ");
  pc3->cd(3);
  pgen0VertPos3->Draw("COLZ");
  pc3->cd(4);
  pgen0VertPos4->Draw("COLZ");
}

/*

  // Histogram
  TH1D *nHits = new TH1D("nHits","",2000,0.,2000.);
  TH1D *nHitsseries = new TH1D("nHitsseries","",2000,0.,2000.);
  TH2D *hitMap = new TH2D("hitMap","",650,-650.,650.,650,-650.,650.);
  TH1D *hitTime = new TH1D("hitTime","",40000,-2000.,2000.);
  TH1D *hitTimeRefCorr = new TH1D("hitTimeRefCorr","",1000,0.,10.);
  TH1D *hitTimeQE = new TH1D("hitTimeQE","",40000,-2000.,2000.);
  TH1D *nHitsTimeCut = new TH1D("nHitsTimeCut","",2000,0.,2000.);
  TH1D *nHitsQE = new TH1D("nHitsQE","",2000,0.,2000.);
  TH1D *nHitsQETimeCut = new TH1D("nHitsQETimeCut","",2000,0.,2000.);
  TH2D *hitMapTimeCut = new TH2D("hitMapTimeCut","",650,-650.,650.,650,-650.,650.);
  TH2D *hitMapQE = new TH2D("hitMapQE","",650,-650.,650.,650,-650.,650.);
  TH2D *hitMapQETimeCut = new TH2D("hitMapQETimeCut","",650,-650.,650.,650,-650.,650.);
  TH1D *lambdaSpectrum = new TH1D("lambdaSpectrum","",1000,0.,1000.);
  TH1D *lambdaSpectrumQE = new TH1D("lambdaSpectrumQE","",1000,0.,1000.);
  TH1D *testRandom = new TH1D("testRandom","",1000,0.,1.);
  TH2D *qeCurve = new TH2D("qeCurve","",1000,0.,1000.,1000,0.,1.);

  TH2D *hitMapPionEvent = new TH2D("hitMapPionEvent","",325,-650.,650.,325,-650.,650.);


  TH2D *gen0Pos = new TH2D("gen0Pos","",25000,-100000.,100000.,1000,-5000.,5000.);
  //TH2D *gen0Pos = new TH2D("gen0Pos","",25000,-1700.,-1600.,1000,-5000.,5000.);
  //TH2D *endPos = new TH2D("endPos","",25000,-100000.,100000.,1000,-5000.,5000.);
  TH2D *endPos = new TH2D("endPos","",25000,-1700.,-1600.,1000,-5000.,5000.);
  TH2D *gen0PosHit = new TH2D("gen0PosHit","",5000,-5000.,5000.,1000,-1000.,1000.);

  TH1D *nPartsMC = new TH1D("nHitsMC","",2000,0.,2000);
  TH1D *nPartsMCseries = new TH1D("nHitsMCseries","",2000,0.,2000);
  TH1D *nPrimaryPartsMCseries = new TH1D("nPrimaryPartsMCseries","",2000,0.,2000.);

  TH2D *mcPvsEtaElec = new TH2D("mcPvsEtaElec","",100,-5.,5.,1000,0.,250.);
  TH2D *mcPvsEtaPion = new TH2D("mcPvsEtaPion","",100,-5.,5.,1000,0.,250.);
  TH2D *mcPvsEtaKaon = new TH2D("mcPvsEtaKaon","",100,-5.,5.,1000,0.,250.);
  TH2D *mcPvsEtaProton = new TH2D("mcPvsEtaProton","",100,-5.,5.,1000,0.,250.);


  // Loop Through Events
  TRandom3 r;
  int NEVENTS = 0;
  int HITEVENTS = 0;
  while(tree_reader.Next()) {

    if(NEVENTS%100 == 0) cout << "Events Processed: " << NEVENTS << endl;

    double timeRef = -1;
    for(unsigned int i=0; i<mcGenStatus.GetSize(); i++)
      {
	if(mcGenStatus[i] == 21 && i == 0)
	  timeRef = mcTime[i];

	//if(NEVENTS == 109)
	//cout << NEVENTS << " " << i << " " << mcGenStatus[i] << " " << mcSimStatus[i] << " " << pdg[i] << " " <<  vertPosX[i] << " " << vertPosY[i] << " " << vertPosZ[i] << " " << mcTime[i] << endl;
      }

    //if(timeRef == -1)
    //cout << NEVENTS << endl;

    int hits = 0;
    int hitsTC = 0;
    int hitsQE = 0;
    int hitsQETC = 0;
    for(unsigned int i=0; i<hitX.GetSize(); i++)
      {
	hitMap->Fill(hitX[i],hitY[i]);
	hitTime->Fill(hitT[i]-timeRef);
	//if(timeRef > -1) hitTimeRefCorr->Fill(hitT[i] - timeRef);
	//if(hitT[i] > timeRef && hitT[i] < timeRef+10.0)
	//if(hitT[i] < 5.850) 
	if((hitT[i]-timeRef) < 8.0 && hitT[i]-timeRef > 0.0)
	  {
	    hitMapTimeCut->Fill(hitX[i],hitY[i]);
	    hitsTC++;
	  }

	

	//if(NEVENTS == 443) hitMapPionEvent->Fill(hitX[i],hitY[i]);

	//if(hitT[i]-timeRef < 0 && i == 0)
	//cout << NEVENTS << " " << i << " " << hitT[i] << " " << timeRef << endl;

	// Calc Photon Wavelength from Deposited Energy
	double lambda = 1239.8/(1e9*hitE[i]);

	lambdaSpectrum->Fill(lambda);

	// Put in QE
	bool kill = false;
	double wavelengthStep = 20.0;
	double qe[26] = {0.25, 0.26, 0.27, 0.30, 0.32, 0.35, 0.36, 0.36, 0.36, 0.36, 0.37, 0.35, 0.30, 0.27, 0.24, 0.20, 0.18, 0.15, 0.13, 0.11, 0.10, 0.09, 0.08, 0.07, 0.05, 0.05};
	int loIndex = -1;
	int hiIndex = -1;
	//double QE = 0.0;

	if(lambda > 160.0 && lambda < 660.0)
	  {
	    if(lambda < 180.0)
	      {
		loIndex = 0;
		hiIndex = 1;
	      }
	    else
	      {
		//bool stop = false;
		for(unsigned int j=1; j<26; j++)
		  {
		    double tmpWavelength = 160.0 + wavelengthStep*j; // 190
		    if(tmpWavelength > lambda)// && !stop)
		      {
			hiIndex = j;
			loIndex = j-1;
			break;
			//stop = true;
		      }
		  }
	      }
	    
	    // Find QE for Specific Wavelength (linear interpolation) 
	    double slope = (qe[hiIndex]-qe[loIndex])/20.0;
	    double intercept = qe[loIndex] - slope*(160.0 + wavelengthStep*loIndex);
	    double workingQE = slope*lambda + intercept;
	    workingQE = workingQE*(30.0/37.0);

	    
	    if(NEVENTS < 5 && i < 10)
	      {
		cout << lambda << " " << loIndex << " " << hiIndex << " " << slope << " " << intercept << " " << workingQE << endl;
	      } 
	    

	    auto rn = r.Rndm();
	    if(rn > workingQE) kill = true;

	    //if(NEVENTS < 5 && i < 10)
	    //cout << NEVENTS << " " << i << " " << rn << endl;

	    testRandom->Fill(rn);
	    qeCurve->Fill(lambda,workingQE);
	  }
	else
	  {
	    kill = true;
	  }

	// Look at hits and wavelength spectrum after QE 
	if(!kill)
	  {
	    hitTimeQE->Fill(hitT[i]-timeRef);
	    lambdaSpectrumQE->Fill(lambda);
	    hitMapQE->Fill(hitX[i],hitY[i]);

	    
	    if(NEVENTS == 51) 
	      {
		hitMapPionEvent->Fill(hitX[i],hitY[i]);
		hitTimeRefCorr->Fill(hitT[i] - timeRef);
	      }
	    

	    hitsQE++;

	    //if(hitT[i] < 5.850) 
	    if((hitT[i]-timeRef) < 8.0 && hitT[i]-timeRef > 0.0)
	      {
		hitMapQETimeCut->Fill(hitX[i],hitY[i]);
		hitsQETC++;
	      }
	  }

	hits++;
	//if(i < 100) cout << hitZ[i] << " " << hitT[i] << endl;
	//cout << NEVENTS << " " << hitX.GetSize() << " " << hitX[i] << " " << hitY[i] << endl;
	//if(i<100) cout << i << " " << hitE[i] << " " << TMath::Sqrt(hitMomX[i]*hitMomX[i]+hitMomY[i]*hitMomY[i]+hitMomZ[i]*hitMomZ[i]) << endl;
      }

    nHits->Fill(hits);
    nHitsseries->SetBinContent(NEVENTS+1,hits);
    nHitsTimeCut->Fill(hitsTC);
    nHitsQE->Fill(hitsQE);
    nHitsQETimeCut->Fill(hitsQETC);

    if(hits > 0)
      HITEVENTS++;

    int partsMC = 0;
    int primPartsMC = 0;
    for(unsigned int i=0; i<mcGenStatus.GetSize(); i++)
      {
	if(mcGenStatus[i] == 0) gen0Pos->Fill(vertPosZ[i],vertPosY[i]);
	//if(mcSimStatus[i] == 0) gen0Pos->Fill(vertPosZ[i],vertPosY[i]);
	if(mcGenStatus[i] == 0 && endPosZ[i] < -1680.0 && endPosZ[i] > -1681.6) gen0PosHit->Fill(vertPosZ[i],vertPosY[i]);
	if(mcGenStatus[i] == 0) endPos->Fill(endPosZ[i],endPosY[i]);

	//if(NEVENTS < 18) cout << NEVENTS << " " << i << " " << mcGenStatus[i] << " " << mcSimStatus[i] << " " << pdg[i] << " " <<  vertPosX[i] << " " << vertPosY[i] << " " << vertPosZ[i] << " " << mcTime[i] << endl;
	//if(mcGenStatus[i] == 1) cout << NEVENTS << " " << i << " " << pdg[i] << " " <<  vertPosX[i] << " " << vertPosY[i] << " " << vertPosZ[i] << " " << mcTime[i] << endl;

	if(mcGenStatus[i] == 1)
	  {
	    TVector3 mom(momX[i],momY[i],momZ[i]);
	    int locpdg = TMath::Abs(pdg[i]);
	    //double mom = TMath::Sqrt(momX[i]*momX[i] + momY[i]*momY[i] + momZ[i]*momZ[i]);
	    if(TMath::Abs(pdg[i]) == 11) mcPvsEtaElec->Fill(mom.PseudoRapidity(),mom.Mag());
	    if(TMath::Abs(pdg[i]) == 211) mcPvsEtaPion->Fill(mom.PseudoRapidity(),mom.Mag());
	    if(TMath::Abs(pdg[i]) == 321) mcPvsEtaKaon->Fill(mom.PseudoRapidity(),mom.Mag());
	    if(TMath::Abs(pdg[i]) == 2212) mcPvsEtaProton->Fill(mom.PseudoRapidity(),mom.Mag());

	    if(TMath::Abs(pdg[i]) == 211)
	      {
		if(mom.PseudoRapidity() < -2.0 && mom.PseudoRapidity() > -2.5 && mom.Mag() > 3.0)
		  cout << NEVENTS << endl;
	      }

	    if(locpdg == 11 || locpdg == 211 || locpdg == 321 || locpdg == 2212)
	      {
		if(mom.PseudoRapidity() < -1.5 && mom.PseudoRapidity() > -3.5)
		  {
		    primPartsMC++;
		  }
	      }
	  }

	if(mcGenStatus[i] == 0)
	  {
	    partsMC++;
	  }
      }

    nPartsMC->Fill(partsMC);
    nPartsMCseries->SetBinContent(NEVENTS+1,partsMC);
    nPrimaryPartsMCseries->SetBinContent(NEVENTS+1,primPartsMC);

    NEVENTS++;
  }

  cout << "Number of Events = " << NEVENTS << endl;
  cout << "Number of Events with Hits = " << HITEVENTS << endl;

  TLine *lhit = new TLine(-1680.81,-5000.,-1680.81,5000.);

  // Draw Histograms
  TCanvas *c1 = new TCanvas("c1","Hits Per Event",800,600);
  c1->Clear();
  c1->Divide(1,1);

  c1->cd(1);
  nHits->Draw("HIST");
  nHitsTimeCut->SetLineColor(kRed);
  nHitsTimeCut->Draw("HISTSAME");
  nHitsQE->SetLineColor(kGreen+2);
  nHitsQE->Draw("HISTSAME");
  nHitsQETimeCut->SetLineColor(kOrange);
  nHitsQETimeCut->Draw("HISTSAME");

  TCanvas *c2 = new TCanvas("c2","Hit Map",1000,1000);
  c2->Clear();
  c2->Divide(1,1);

  c2->cd(1);
  hitMap->Draw("COLZ");

  TCanvas *c3 = new TCanvas("c3","Vertex",1000,1000);
  c3->Clear();
  c3->Divide(1,1);

  c3->cd(1);
  gen0Pos->Draw("COLZ");
  lhit->Draw("SAME");

  TCanvas *c4 = new TCanvas("c4","End Position",1000,1000);
  c4->Clear();
  c4->Divide(1,1);

  c4->cd(1);
  endPos->Draw("COLZ");
  lhit->Draw("SAME");

  TCanvas *c5 = new TCanvas("c5","Vertex With Hit",1000,1000);
  c5->Clear();
  c5->Divide(1,1);

  c5->cd(1);
  gen0PosHit->Draw("COLZ");

  TCanvas *c6 = new TCanvas("c6","Hit Time",800,600);
  c6->Clear();
  c6->Divide(1,1);

  c6->cd(1);
  hitTime->Draw("HIST");
  hitTimeQE->SetLineColor(kRed);
  hitTimeQE->Draw("HISTSAME");

  TCanvas *c7 = new TCanvas("c7","Hit Map (Time Cut)",1000,1000);
  c7->Clear();
  c7->Divide(1,1);

  c7->cd(1);
  hitMapTimeCut->Draw("COLZ");

  TCanvas *c8 = new TCanvas("c8","Hit Map Ratio",1000,1000);
  c8->Clear();
  c8->Divide(1,1);

  TH2D *hitMapTimeCutC1 = (TH2D *)hitMapTimeCut->Clone();
  hitMapTimeCutC1->Divide(hitMap);

  c8->cd(1);
  hitMapTimeCutC1->Draw("COLZ");

  TCanvas *c9 = new TCanvas("c9","Hit Map (QE Cut)",1000,1000);
  c9->Clear();
  c9->Divide(1,1);

  c9->cd(1);
  hitMapQE->Draw("COLZ");

  TCanvas *c10 = new TCanvas("c10","Spectra of Photons hitting Sensor",800,600);
  c10->Clear();
  c10->Divide(1,1);

  c10->cd(1);
  lambdaSpectrum->Draw("HIST");
  lambdaSpectrumQE->SetLineColor(kRed);
  lambdaSpectrumQE->Draw("HISTSAME");

  TCanvas *c11 = new TCanvas("c11","Random Number Test and QE Spectrum",1600,600);
  c11->Clear();
  c11->Divide(2,1);

  c11->cd(1);
  testRandom->Draw("HIST");

  c11->cd(2);
  qeCurve->Draw("COLZ");

  TCanvas *c12 = new TCanvas("c12","Hit Map (QE and Time Cut)",1000,1000);
  c12->Clear();
  c12->Divide(1,1);

  c12->cd(1);
  hitMapQETimeCut->Draw("COLZ");

  TCanvas *c13 = new TCanvas("c13","Hit Time Reference Corrected",800,600);
  c13->Clear();
  c13->Divide(1,1);

  c13->cd(1);
  hitTimeRefCorr->Draw("HIST");

  TCanvas *c14 = new TCanvas("c14","MC Particle Distributions",800,600);
  c14->Clear();
  c14->Divide(2,2);

  c14->cd(1);
  mcPvsEtaElec->Draw("COLZ");
  c14->cd(2);
  mcPvsEtaPion->Draw("COLZ");
  c14->cd(3);
  mcPvsEtaKaon->Draw("COLZ");
  c14->cd(4);
  mcPvsEtaProton->Draw("COLZ");

  TCanvas *c15 = new TCanvas("c15","Hit Map Pion Event",1000,1000);
  c15->Clear();
  c15->Divide(1,1);

  c15->cd(1);
  hitMapPionEvent->Draw("COLZ");

  TCanvas *c16 = new TCanvas("c16","Simulation Hits Per Event",800,600);
  c16->Clear();
  c16->Divide(1,1);

  c16->cd(1);
  nPartsMC->Draw("HIST");

  TCanvas *c17 = new TCanvas("c17","Simulation Particles In Each Event",800,600);
  c17->Clear();
  c17->Divide(1,1);

  c17->cd(1);
  nPartsMCseries->Draw("HIST");

  TCanvas *c18 = new TCanvas("c18","pfRICH Hits In Each Event",800,600);
  c18->Clear();
  c18->Divide(1,1);

  c18->cd(1);
  nHitsseries->Draw("HIST");
  nPrimaryPartsMCseries->SetLineColor(kRed);
  nPrimaryPartsMCseries->Draw("HISTSAME");

}
*/
